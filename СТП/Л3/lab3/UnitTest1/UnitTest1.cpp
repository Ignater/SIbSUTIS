#include "pch.h"
#include "CppUnitTest.h"
#include "../ConsoleApplication1/lablib3.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(Test11)
		{
			int x_a = 1;
			int y_a = 2;
			int z_a = 3;
			int x_e = 3;
			int y_e = 2;
			int z_e = 1;
			lablib3::l31(x_a, y_a, z_a);
			Assert::AreEqual(x_e, x_a);
			Assert::AreEqual(y_e, y_a);
			Assert::AreEqual(z_e, z_a);
		}

		TEST_METHOD(Test21)
		{
			int x = 150;
			int y = 180;
			int e = 30;
			int r = lablib3::l32(x, y);
			Assert::AreEqual(r, e);
		}
		TEST_METHOD(Test31)
		{
			int x = 12345;
			int r = lablib3::l33(x);
			int e = 24;
			Assert::AreEqual(r, e);
		}

		TEST_METHOD(Test41)
		{
			const int n = 3;
			double** A = new double* [n];
			for (int i = 0; i < n; ++i)
			{
				A[i] = new double[n];
			}
			A[0][0] = 1.0; A[0][1] = 3.0; A[0][2] = 3.0;
			A[1][0] = 4.0; A[1][1] = 5.0; A[1][2] = 5.0;
			A[2][0] = 7.0; A[2][1] = 8.0; A[2][2] = 9.0;
			int e = 11;
			int r = lablib3::l34(A, n);
			Assert::AreEqual(r, e);
		}
	};
}
