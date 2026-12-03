#include "EmployeeDirectory.h"
#include <fstream>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

// Настраиваем консоль Windows для русского текста.
void setupConsole() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

// Создаём сотрудника и проверяем его данные.
Employee::Employee(int id, std::string name, std::string department, int experience, int salary)
    : id(id), name(std::move(name)), department(std::move(department)),
          experience(experience), salary(salary) {
    if (this->name.find_first_not_of(" \t\r\n") == std::string::npos
        || this->department.find_first_not_of(" \t\r\n") == std::string::npos) {
        throw std::invalid_argument("Имя и отдел должны быть заполнены");
    }
    if (id < 1 || id > 1000000 || experience < 0 || experience > 80
        || salary < 0 || salary > 1000000000) throw std::out_of_range("Поля сотрудника вне диапазона");
}

int Employee::number() const { return id; }

const std::string& Employee::fullName() const { return name; }

const std::string& Employee::unit() const { return department; }

int Employee::years() const { return experience; }

int Employee::pay() const { return salary; }

// Печатаем данные сотрудника, должность и обязанности.
void Employee::print() const {
    std::cout << '#' << id << ' ' << name << " | " << title() << " | " << department
              << " | " << experience << " лет | " << salary << " руб. | " << duty() << '\n';
}

// Записываем данные сотрудника в файл.
void Employee::write(std::ostream& file) const {
    file << type() << ' ' << id << ' ' << experience << ' ' << salary << ' '
         << std::quoted(name) << ' ' << std::quoted(department) << '\n';
}

int Manager::type() const { return 1; }

const char* Manager::title() const { return "Менеджер"; }

const char* Manager::duty() const { return "распределяет задачи"; }

int Developer::type() const { return 2; }

const char* Developer::title() const { return "Разработчик"; }

const char* Developer::duty() const { return "пишет код"; }

int Intern::type() const { return 3; }

const char* Intern::title() const { return "Стажёр"; }

const char* Intern::duty() const { return "учится у наставника"; }

// Проверяем, есть ли сотрудники в справочнике.
void EmployeeDirectory::requireEmployees() const {
    if (employees.empty()) throw std::logic_error("Список сотрудников пуст");
}

// Добавляем сотрудника с уникальным ID.
void EmployeeDirectory::add(std::unique_ptr<Employee> employee) {
    if (employees.size() >= 10000) throw std::out_of_range("В справочнике уже 10000 сотрудников");
    auto sameNumber = [&](const auto& current) { return current->number() == employee->number(); };
    if (std::any_of(employees.begin(), employees.end(), sameNumber)) {
        throw std::invalid_argument("Сотрудник с таким ID уже существует");
    }
    employees.push_back(std::move(employee));
}

// Удаляем сотрудника по ID.
void EmployeeDirectory::remove(int id) {
    requireEmployees();
    auto match = std::find_if(employees.begin(), employees.end(),
                              [id](const auto& employee) { return employee->number() == id; });
    if (match == employees.end()) throw std::out_of_range("Сотрудник с таким ID не найден");
    employees.erase(match);
}

// Проверяем номер строки и возвращаем сотрудника.
const Employee& EmployeeDirectory::at(int position) const {
    requireEmployees();
    if (position < 1 || static_cast<std::size_t>(position) > employees.size()) {
        throw std::out_of_range("В списке нет строки с таким номером");
    }
    return *employees[static_cast<std::size_t>(position - 1)];
}

// Сортируем сотрудников по зарплате, стажу или имени.
void EmployeeDirectory::sort(int criterion) {
    requireEmployees();
    std::stable_sort(employees.begin(), employees.end(), [criterion](const auto& a, const auto& b) {
        if (criterion == 1) return a->pay() < b->pay();
        if (criterion == 2) return a->years() < b->years();
        return a->fullName() < b->fullName();
    });
}

// Печатаем весь список сотрудников.
void EmployeeDirectory::showAll() const {
    showMatches([](const Employee&) { return true; });
}

// Сохраняем справочник в файл.
    void EmployeeDirectory::save(const std::filesystem::path& path) const {
        std::ofstream file(path);
        if (!file) throw std::runtime_error("Не удалось открыть файл для записи");
        file << "EMPLOYEES1 " << employees.size() << '\n';
        for (const auto& employee : employees) employee->write(file);
        file.close();
        if (!file) throw std::runtime_error("Не удалось записать файл полностью");
    }

    // Загружаем справочник из файла.
    void EmployeeDirectory::load(const std::filesystem::path& path) {
        std::ifstream file(path);
        if (!file) throw std::runtime_error("Не удалось открыть файл для загрузки");
        std::string format;
        std::size_t count;
        if (!(file >> format >> count) || format != "EMPLOYEES1" || count > 10000) {
            throw std::runtime_error("Некорректный заголовок файла");
        }
        EmployeeDirectory next;
        for (std::size_t i = 0; i < count; ++i) {
            int type, id, years, salary;
            std::string name, department;
            if (!(file >> type >> id >> years >> salary >> std::quoted(name) >> std::quoted(department))) {
                throw std::runtime_error("Не удалось прочитать запись сотрудника");
            }
            next.add(makeEmployee(type, id, name, department, years, salary));
        }
        file >> std::ws;
        if (!file.eof() || file.bad()) throw std::runtime_error("После записей остались лишние данные");
        employees.swap(next.employees);
    }

// Создаём сотрудника выбранной должности.
std::unique_ptr<Employee> makeEmployee(int type, int id, const std::string& name,
                                             const std::string& department, int years, int salary) {
    switch (type) {
        case 1: return std::make_unique<Manager>(id, name, department, years, salary);
        case 2: return std::make_unique<Developer>(id, name, department, years, salary);
        case 3: return std::make_unique<Intern>(id, name, department, years, salary);
        default: throw std::invalid_argument("Неизвестная должность");
    }
}
