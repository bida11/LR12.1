#include "pch.h"
#include "CppUnitTest.h"
#include <cstdio>

#define UNIT_TEST
#include "C:\\Users\\sasab\\source\\repos\\LR12.1\\LR12.1\\LR12.1.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTests
{
    TEST_CLASS(FileTests)
    {
    public:
        TEST_METHOD(CheckFileFunctions)
        {
            // Українські символи: L'\u0456' ('і'), L'\u043A' ('к'), L'\u0431' ('б')
            Assert::IsTrue(isTarget(L'\u0456') != 0);
            Assert::IsTrue(isTarget(L'\u043A') != 0);
            Assert::IsTrue(isTarget(L'\u0431') == 0);

            // Англійські символи та цифри
            Assert::IsTrue(isTarget(L'i') != 0);
            Assert::IsTrue(isTarget(L'k') != 0);
            Assert::IsTrue(isTarget(L'b') == 0);
            Assert::IsTrue(isTarget(L'1') == 0);

            const char* src = "test.dat";
            const char* dst = "out.dat";

            std::remove(src);
            std::remove(dst);

            // L"\u0431\u04561\u043C\u043A\u0430!" == L"бі1мка!"
            Assert::IsTrue(createFile(src, L"\u0431\u04561\u043C\u043A\u0430!") != 0);
            Assert::AreEqual(4, filterFile(src, dst));

            FILE* f = nullptr;
            Assert::AreEqual(0, fopen_s(&f, dst, "rb"));
            Assert::IsNotNull(f);

            wchar_t ch = 0;
            // L"\u0456\u043C\u043A\u0430" == L"імка"
            const wchar_t* expected = L"\u0456\u043C\u043A\u0430";
            for (int i = 0; i < 4; i++)
            {
                Assert::AreEqual<size_t>(1, fread(&ch, sizeof(ch), 1, f));
                Assert::AreEqual<wchar_t>(expected[i], ch);
            }
            Assert::AreEqual<size_t>(0, fread(&ch, sizeof(ch), 1, f));

            fclose(f);
            std::remove(src);
            std::remove(dst);
        }
    };
}