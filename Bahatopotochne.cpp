#include <iostream>
#include <string>
#include <thread>
#include <chrono>
#include <future>
#include <windows.h> //для кирилиці

std::string check_assignment(std::string student_name, int score_to_get) {
    //імітація роботи: затримка на 1 секунду
    std::this_thread::sleep_for(std::chrono::seconds(1));

    // Повернення результату
    return "Студент " + student_name + " отримав " + std::to_string(score_to_get) + " балів.";
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    std::cout << "=== Початок перевірки завдань ===" << std::endl;

    //асинхронний запуск перевірки для двох студентів
    std::future<std::string> future1 = std::async(
        std::launch::async, //явно вказуємо, що потрібен новий потік
        check_assignment,
        "Анна Іваненко",
        95
    );

    std::future<std::string> future2 = std::async(
        std::launch::async, //2
        check_assignment,
        "Пнтро Коваль",
        88
    );

    //імітація іншої роботи в головному потоці

    std::cout << "\nГоловний потік: Оцінюю наступне завдання (поки чекаю результати)..." << std::endl;
    for (int i = 0; i < 3; ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        std::cout << "Головний потік: ... " << (i + 1) << "0% іншої роботи виконано." << std::endl;
    }
    std::cout << "Головний потік: Інша робота майже завершена. Очікую результати..." << std::endl;

    //отримання та виведення результатів
    try {
        std::string result1 = future1.get();
        std::string result2 = future2.get();

        std::cout << "\n--- Результати перевірки ---" << std::endl;
        std::cout << "Результат 1: " << result1 << std::endl;
        std::cout << "Результат 2: " << result2 << std::endl;
    }
    catch (const std::exception& e) {
        std::cerr << "Виникла помилка: " << e.what() << std::endl;
    }

    std::cout << "\n--- Усі завдання перевірено ---" << std::endl;

    return 0;
}