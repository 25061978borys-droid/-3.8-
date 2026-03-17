#include "pch.h"
#include "CppUnitTest.h"
#include "../№3.8/Source.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest38ПКР
{
	TEST_CLASS(UnitTest38ПКР)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{// Створюємо вхідний список
            Node* head = nullptr;
            Node* tail = nullptr;

            addToTail(head, tail, { "First", 100.0, "док" });
            addToTail(head, tail, { "Second", 200.0, "док" });

            // Перевіряємо зв'язок "назад"
            Assert::IsNotNull(tail->prev);
            Assert::AreEqual(string("First"), tail->prev->data.lastName);

            // Перевіряємо зв'язок "вперед"
            Assert::AreEqual(string("Second"), head->next->data.lastName);
		}
	};
}
