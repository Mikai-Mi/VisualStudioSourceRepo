#include "pch.h"
#include "CppUnitTest.h"
#include "../BankAccount/BankAccount.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace BankAccountUnitTest
{
	TEST_CLASS(BankAccountUnitTest)
	{
	public:
		TEST_METHOD(TestWplat)
		{
			BankAccount user1("Michael White", "67160000030002000111111001", 500.56);
			user1.Wplac(200.f);
			Assert::AreEqual(700.56f, user1.checkBalance(), 0.001f);
		}
		TEST_METHOD(TestWyplat) {
			BankAccount user3("Cheryl Manson", "01955555145706668248041932", 5340.5);
			user3.Wyplac(300.56f);
			Assert::AreEqual(5039.94f, user3.checkBalance(), 0.001f);
		}
		TEST_METHOD(TestPrzelewu) {
			BankAccount user5("Leon S. Kennedy", "84531854985406018154756980", 3498.7);
			BankAccount user6("Ashley Graham", "34753952398805916080887183", 7469.9);

			user5.Przelej(3000.7f, "34753952398805916080887183");

			Assert::AreEqual(498.f, user5.checkBalance(), 0.001f);
			Assert::AreEqual(10470.6f, user6.checkBalance(), 0.001f);
		}
	};
}
