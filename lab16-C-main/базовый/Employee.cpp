#include "Employee.h"
#include <iostream>
#include <utility>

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

// Заполняет общие поля сотрудника: имя, номер и стаж.
Employee::Employee(std::string name, int id, int experience)
    : name(std::move(name)), id(id), experience(experience) {}

// Печатаем данные сотрудника и его действие.
void Employee::print() const {
    std::cout << '#' << id << ' ' << name << ", стаж: " << experience << " лет — ";
    work();
}

void Manager::manage() const { std::cout << "распределяет задачи\n"; }
void Manager::work() const { manage(); }

void Developer::code() const { std::cout << "пишет код\n"; }
void Developer::work() const { code(); }

void Intern::learn() const { std::cout << "учится у наставника\n"; }
void Intern::work() const { learn(); }
