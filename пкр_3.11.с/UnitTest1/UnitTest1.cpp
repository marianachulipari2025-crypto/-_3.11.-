#include "pch.h"
#include "CppUnitTest.h"

#define main main_disabled_for_tests 

#include "../пкр_3.11.с/main.cpp" 

#undef main

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:

		TEST_METHOD(TestPushToList)
		{
			ListNode* head = nullptr;

			pushToList(head, { 5, 7 });

			Assert::IsNotNull(head, L"Список не повинен бути порожнім після додавання");
			Assert::AreEqual(5, head->data.x, L"Координата X збережена неправильно");
			Assert::AreEqual(7, head->data.y, L"Координата Y збережена неправильно");

			clearList(head); 
		}

		TEST_METHOD(TestPopFromList)
		{
			ListNode* head = nullptr;

			pushToList(head, { 1, 1 });
			pushToList(head, { 2, 2 }); 

			Point p = popFromList(head);

			Assert::AreEqual(2, p.x, L"Має бути вилучений останній доданий елемент (LIFO)");
			Assert::IsNotNull(head, L"У списку ще має залишитись один елемент");

			clearList(head);
		}

		TEST_METHOD(TestSortList)
		{
			ListNode* head = nullptr;

			pushToList(head, { 3, 3 });
			pushToList(head, { 2, 5 });
			pushToList(head, { 1, 1 });

			sortList(head); 

			Point p1 = popFromList(head);
			Assert::AreEqual(1, p1.x);

			Point p2 = popFromList(head);
			Assert::AreEqual(2, p2.x);

			Point p3 = popFromList(head);
			Assert::AreEqual(3, p3.x);
		}

		TEST_METHOD(TestFindMazePath_Success)
		{
			int maze[HEIGHT][WIDTH] = { 0 };
			maze[0][0] = 1; maze[0][1] = 1; maze[0][2] = 1;

			bool visited[HEIGHT][WIDTH] = { false };
			ListNode* pathStack = nullptr;

			bool success = findMazePath(maze, 0, 0, 2, 0, visited, pathStack);

			Assert::IsTrue(success, L"Шлях мав бути знайдений");
			Assert::IsNotNull(pathStack, L"Стек шляху не має бути порожнім");

			clearList(pathStack);
		}

		TEST_METHOD(TestFindMazePath_Fail)
		{
			int maze[HEIGHT][WIDTH] = { 0 };
			maze[0][0] = 1;
			maze[4][4] = 1;

			bool visited[HEIGHT][WIDTH] = { false };
			ListNode* pathStack = nullptr;

			bool success = findMazePath(maze, 0, 0, 4, 4, visited, pathStack);

			Assert::IsFalse(success, L"Шляху немає, функція мала повернути false");
			Assert::IsNull(pathStack, L"Стек мав очиститися (відкотитися) через відсутність шляху");
		}
	};
}