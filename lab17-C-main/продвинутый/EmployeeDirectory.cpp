#include "EmployeeDirectory.h"
#include <charconv>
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

// Читаем строку целиком.
std::string readLine(const char* prompt, bool allowEmpty = false) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) throw std::runtime_error("Ввод завершён");
        if (allowEmpty || line.find_first_not_of(" \t\r") != std::string::npos) return line;
        std::cout << "Ошибка: строка должна быть заполнена.\n";
    }
}

// Разбираем целое число из строки и проверяем диапазон.
int parseNumber(const std::string& line, int low, int high) {
    auto first = line.find_first_not_of(" \t\r");
    if (first == std::string::npos) throw std::invalid_argument("Ожидалось целое число");
    auto last = line.find_last_not_of(" \t\r");
    int value = 0;
    const char* begin = line.data() + first;
    const char* end = line.data() + last + 1;
    if (*begin == '+') {
        ++begin;
        if (begin == end || *begin < '0' || *begin > '9') throw std::invalid_argument("Ожидалось целое число");
    }
    auto [stop, error] = std::from_chars(begin, end, value);
    if (error == std::errc::invalid_argument || stop != end) throw std::invalid_argument("Ожидалось целое число");
    if (error == std::errc::result_out_of_range || value < low || value > high) {
        throw std::out_of_range("Число должно быть от " + std::to_string(low) + " до " + std::to_string(high));
    }
    return value;
}

// Запрашиваем целое число из заданного диапазона.
int readNumber(const char* prompt, int low, int high) {
    while (true) {
        auto line = readLine(prompt, true);
        try {
            return parseNumber(line, low, high);
        } catch (const std::logic_error& error) {
            std::cout << "Ошибка: " << error.what() << '\n';
        }
    }
}

// Читаем данные нового сотрудника и добавляем его в справочник.
void addEmployee(EmployeeDirectory& directory) {
    int type = readNumber("Должность (1 менеджер, 2 разработчик, 3 стажёр): ", 1, 3);
    int id = readNumber("ID: ", 1, 1000000);
    std::string name = readLine("Имя: ");
    std::string department = readLine("Отдел: ");
    int years = readNumber("Стаж в годах: ", 0, 80);
    int salary = readNumber("Зарплата в рублях: ", 0, 1000000000);
    directory.add(makeEmployee(type, id, name, department, years, salary));
    std::cout << "Добавлено.\n";
}

// Ищем по имени, отделу или стажу.
void search(const EmployeeDirectory& directory) {
    int choice = readNumber("По чему искать (1 имя, 2 отдел, 3 стаж): ", 1, 3);
    if (choice == 3) {
        int years = readNumber("Стаж в годах: ", 0, 80);
        directory.showMatches([years](const Employee& employee) { return employee.years() == years; });
    } else {
        std::string part = readLine("Текст запроса с учётом регистра: ");
        directory.showMatches([&](const Employee& employee) {
            const auto& field = choice == 1 ? employee.fullName() : employee.unit();
            return field.find(part) != std::string::npos;
        });
    }
}

// Сохраняем справочник по указанному пути.
void save(const EmployeeDirectory& directory) {
    while (true) {
        auto name = readLine("Путь файла (пустая строка — отмена): ", true);
        if (name.empty()) return;
        try {
            directory.save(std::filesystem::u8path(name));
            std::cout << "Сохранено.\n";
            return;
        } catch (const std::runtime_error& error) {
            std::cout << "Ошибка: " << error.what() << ". Попробуйте другой путь.\n";
        }
    }
}

// Обрабатываем команды меню справочника.

void runDirectoryMenu() {
    EmployeeDirectory directory;
    while (std::cin) {
        std::cout << "\n1 Добавить | 2 Список | 3 Сортировка | 4 Поиск | 5 Удалить\n"
                  << "6 Карточка по номеру строки | 7 Сохранить | 8 Загрузить | 0 Выход\n";
        try {
            int choice = readNumber("Команда: ", 0, 8);
            if (choice == 0) break;
            switch (choice) {
                case 1: addEmployee(directory); break;
                case 2: directory.showAll(); break;
                case 3:
                    directory.sort(readNumber("Критерий (1 зарплата, 2 стаж, 3 имя): ", 1, 3));
                    directory.showAll();
                    break;
                case 4: search(directory); break;
                case 5:
                    directory.remove(readNumber("ID: ", 1, 1000000));
                    std::cout << "Удалено.\n";
                    break;
                case 6:
                    directory.at(readNumber("Номер строки: ", 1, 10000)).print();
                    break;
                case 7: save(directory); break;
                case 8:
                    directory.load(std::filesystem::u8path(readLine("Путь файла: ")));
                    std::cout << "Загружено.\n";
                    break;
            }
        } catch (const std::exception& error) {
            if (std::cin) std::cout << "Ошибка: " << error.what() << '\n';
        }
    }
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
