#include "pch.h"
#include "CppUnitTest.h"

#include "../main-project/bank_operation.h"
#include "../main-project/processing.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace unittestproject
{
    TEST_CLASS(unittestproject)
    {
    public:
        TEST_METHOD(TestIncomeOnly)
        {
            bank_operation op1;
            strcpy_s(op1.type, "приход");
            op1.sum = 1000.0;

            bank_operation op2;
            strcpy_s(op2.type, "приход");
            op2.sum = 500.0;

            bank_operation* arr[2] = { &op1, &op2 };
            double result = process(arr, 2);
            Assert::AreEqual(1500.0, result, 0.001, L"Должно быть 1500.0");
        }

        TEST_METHOD(TestIncomeAndExpense)
        {
            bank_operation op1;
            strcpy_s(op1.type, "приход");
            op1.sum = 2000.0;

            bank_operation op2;
            strcpy_s(op2.type, "расход");
            op2.sum = 300.0;

            bank_operation op3;
            strcpy_s(op3.type, "расход");
            op3.sum = 700.0;

            bank_operation* arr[3] = { &op1, &op2, &op3 };
            double result = process(arr, 3);
            Assert::AreEqual(1000.0, result, 0.001, L"Должно быть 1000.0");
        }

        TEST_METHOD(TestEmpty)
        {
            bank_operation* arr[1] = { nullptr };
            double result = process(arr, 0);
            Assert::AreEqual(0.0, result, 0.001, L"Должно быть 0.0");
        }

        TEST_METHOD(TestNegativeBalance)
        {
            bank_operation op1;
            strcpy_s(op1.type, "расход");
            op1.sum = 1500.0;

            bank_operation op2;
            strcpy_s(op2.type, "приход");
            op2.sum = 500.0;

            bank_operation* arr[2] = { &op1, &op2 };
            double result = process(arr, 2);
            Assert::AreEqual(-1000.0, result, 0.001, L"Должно быть -1000.0");
        }
    };
}