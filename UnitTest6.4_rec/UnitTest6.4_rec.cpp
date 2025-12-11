#include "pch.h"
#include "CppUnitTest.h"
#include "../PR6.4_rec/Lab6.4_rec.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestLab064rec
{
	TEST_CLASS(UnitTestLab064rec)
	{
	public:

		// Тест для завдання 1.1: Кількість елементів, більших С
		TEST_METHOD(TestCountGreaterRec)
		{
			// Arrange
			int n = 5;
			double C = 2.5;
			// Елементи: 5.0 та 10.0 більші за 2.5 (всього 2)
			double* arr = new double[n] { 1.0, 5.0, -3.0, 10.0, 2.0 };
			int expectedCount = 2;

			// Act
			// Викликаємо рекурсивну функцію з i=0
			int actualCount = CountGreaterRec(arr, n, 0, C);

			// Assert
			Assert::AreEqual(expectedCount, actualCount);

			delete[] arr;
		}

		// Тест для завдання 1.2: Добуток після максимального за модулем
		TEST_METHOD(TestProductAfterMaxModRec)
		{
			// Arrange
			int n = 5;
			// Макс за модулем: -10.0 (індекс 2).
			// Елементи після нього: 2.0 та 3.0.
			// Добуток: 2.0 * 3.0 = 6.0
			double* arr = new double[n] { 1.5, 4.0, -10.0, 2.0, 3.0 };
			double expectedProduct = 6.0;

			// Act
			// Викликаємо функцію-обгортку, яку ми створили
			double actualProduct = GetProductAfterMaxModTask(arr, n);

			// Assert
			Assert::AreEqual(expectedProduct, actualProduct, 0.00001);

			delete[] arr;
		}

		// Тест для завдання 2: Трансформація масиву (рекурсивна)
		TEST_METHOD(TestTransformTaskRec)
		{
			// Arrange
			int n = 5;
			// Вхідний:  { 5.0, -3.0, 0.0, -1.0, 2.0 }
			// Очікуємо спочатку від'ємні: {-3.0, -1.0}
			// Потім додатні (та нуль): {5.0, 0.0, 2.0}
			double* arr = new double[n] { 5.0, -3.0, 0.0, -1.0, 2.0 };

			// Act
			TransformTask(arr, n);

			// Assert
			// Перевірка порядку
			Assert::AreEqual(-3.0, arr[0], 0.0001);
			Assert::AreEqual(-1.0, arr[1], 0.0001);
			Assert::AreEqual(5.0, arr[2], 0.0001);
			Assert::AreEqual(0.0, arr[3], 0.0001);
			Assert::AreEqual(2.0, arr[4], 0.0001);

			delete[] arr;
		}
	};
}