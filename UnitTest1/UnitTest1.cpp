#include "pch.h"
#include "CppUnitTest.h"
#include "../lab_11_1/lab_11_1.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
			const char* fName = "data.dat";
			const char* resName = "result.dat";
			ofstream f(fName, ios::binary);
			int numbers[] = { 10, -5, 30, 0, -20, 15 };
			for (int num : numbers) {
				f.write((char*)&num, sizeof(int));
			}
			f.close();
			Process(fName, resName);
			ifstream res(resName, ios::binary);
			int maxVal, minVal;
			res.read((char*)&maxVal, sizeof(int));
			res.read((char*)&minVal, sizeof(int));
			res.close();
			Assert::AreEqual(30, maxVal);
			Assert::AreEqual(-20, minVal);

		}
	};
}
