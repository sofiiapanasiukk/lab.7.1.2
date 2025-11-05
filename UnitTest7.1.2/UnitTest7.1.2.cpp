#include "pch.h"
#include "CppUnitTest.h"
#include "../lab.7.1.2/lab.7.1.2.cpp"


using namespace Microsoft::VisualStudio::CppUnitTestFramework;

// --- Функції вже підключені через .h ---
// --- Ми НЕ копіюємо їх сюди ---

namespace UnitTest_Recursive
{
    TEST_CLASS(UnitTest_Recursive)
    {
    public:

        // --- Допоміжні функції для тестів ---
        int** CreateTestMatrix(int rowCount, int colCount, int* data) {
            int** a = new int* [rowCount];
            for (int i = 0; i < rowCount; i++) {
                a[i] = new int[colCount];
                for (int j = 0; j < colCount; j++) {
                    a[i][j] = data[i * colCount + j];
                }
            }
            return a;
        }
        void DeleteMatrix(int** a, int rowCount) {
            for (int i = 0; i < rowCount; i++) delete[] a[i];
            delete[] a;
        }
        // ---

        // 🔹 Тест 1: Перевірка рекурсивної функції Calc
        TEST_METHOD(TestCalc_Recursive)
        {
            // Arrange
            const int r = 3, c = 3;
            // Критерій: "все, крім від'ємних парних" (тобто -2 не пройде)
            // Елементи: 1, 2, 3, -1, -3, 4, 5, -7. Сума = 4, К-сть = 8
            int data[] = { 1, 2, 3,
                          -1, -2, -3,
                           4, 5, -7 };
            int** a = CreateTestMatrix(r, c, data);
            int S = 0, k = 0;

            // Act
            // Викликаємо головну рекурсивну функцію з 0-го рядка
            Calc(a, r, c, S, k, 0);

            // Assert
            Assert::AreEqual(4, S, L"Сума розрахована неправильно.");
            Assert::AreEqual(8, k, L"Кількість розрахована неправильно.");
            Assert::AreEqual(-2, a[1][1], L"Елемент, що не входить до критерію, був змінений.");
            Assert::AreEqual(0, a[0][0], L"Елемент, що входить до критерію, не був замінений на 0.");

            DeleteMatrix(a, r);
        }

        // 🔹 Тест 2: Перевірка рекурсивної функції Sort
        TEST_METHOD(TestSort_Recursive)
        {
            // Arrange
            const int r = 4, c = 4; // Потрібно 4 стовпці для 3-го ключа (індекс 3)
            // Ключі: [0]↑, [1]↑, [3]↓
            int initialData[] = { 5, 1, 99, 10,   // R0
                                  3, 8, 99, 20,   // R1
                                  5, 1, 99, 50,   // R2
                                  5, 2, 99, 30 }; // R3
            int** a = CreateTestMatrix(r, c, initialData);

            int expectedData[] = { 3, 8, 99, 20,  // R1
                                   5, 1, 99, 50,  // R2 (50 > 10)
                                   5, 1, 99, 10,  // R0
                                   5, 2, 99, 30 };// R3
            int** expected = CreateTestMatrix(r, c, expectedData);

            // Act
            // Викликаємо головну рекурсивну функцію з 0-го проходу
            
            Sort(a, r, c, 0);

            // Assert
            for (int i = 0; i < r; i++)
                for (int j = 0; j < c; j++)
                    Assert::AreEqual(expected[i][j], a[i][j], L"Матриця відсортована неправильно.");

            DeleteMatrix(a, r);
            DeleteMatrix(expected, r);
        }
    };
}