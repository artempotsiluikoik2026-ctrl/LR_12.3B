#define _CRT_SECURE_NO_WARNINGS
#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include <cstring>
#include "../ЛР 12.3 B/Students.h"
#include "../ЛР 12.3 B/Students.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

// створює файл із трьох студентів
void MakeFile(char* fname)
{
	Student s[3] = {};

	strcpy_s(s[0].surname, "Petrenko");
	s[0].specialty = COMPUTER_SCIENCE;
	s[0].physics = 5;

	strcpy_s(s[1].surname, "Koval");
	s[1].specialty = INFORMATICS;
	s[1].physics = 3;

	strcpy_s(s[2].surname, "Bondar");
	s[2].specialty = COMPUTER_SCIENCE;
	s[2].physics = 3;

	ofstream f(fname, ios::binary);
	for (int i = 0; i < 3; i++)
		f.write((char*)&s[i], sizeof(Student));
}

namespace UnitTest
{
	TEST_CLASS(UnitTest)
	{
	public:

		TEST_METHOD(TestSortBIN)
		{
			char fname[] = "sort.bin";
			MakeFile(fname);

			SortBIN(fname);

			ifstream f(fname, ios::binary);
			Student s;

			f.read((char*)&s, sizeof(Student));
			Assert::AreEqual("Koval", s.surname);

			f.read((char*)&s, sizeof(Student));
			Assert::AreEqual("Bondar", s.surname);

			f.read((char*)&s, sizeof(Student));
			Assert::AreEqual("Petrenko", s.surname);
		}

		TEST_METHOD(TestBuildIndex)
		{
			char fname[] = "index.bin";
			char iname[] = "index.idx";
			MakeFile(fname);

			BuildIndex(fname, iname);

			ifstream f(iname, ios::binary);
			int a[3];
			f.read((char*)a, sizeof(a));

			Assert::AreEqual(1, a[0]);     // Koval
			Assert::AreEqual(2, a[1]);     // Bondar
			Assert::AreEqual(0, a[2]);     // Petrenko
		}

		TEST_METHOD(TestBinSearch)
		{
			char fname[] = "search.bin";
			char iname[] = "search.idx";
			MakeFile(fname);
			BuildIndex(fname, iname);

			Student key = {};
			strcpy_s(key.surname, "Petrenko");
			key.specialty = COMPUTER_SCIENCE;
			key.physics = 5;

			Assert::AreEqual(0, BinSearch(fname, iname, key));    // знайдено

			strcpy_s(key.surname, "Melnyk");
			Assert::AreEqual(-1, BinSearch(fname, iname, key));   // не знайдено
		}
	};
}