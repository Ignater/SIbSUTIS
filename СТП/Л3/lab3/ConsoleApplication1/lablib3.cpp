#include "lablib3.h"
#include "../UnitTest1/pch.h"

	void lablib3::l31(int& x, int& y, int& z) {
        if (x < y)
        {
            int temp = x;
            x = y;
            y = temp;
        }
        if (y < z)
        {
            int temp = y;
            y = z;
            z = temp;
        }
        if (x < y)
        {
            int temp = x;
            x = y;
            y = temp;
        }
	}

    int lablib3::l32(int x, int y) {
        int max = x;
        if (x < y) {
            max = y;
        }
        int max_div = 1;
        for (int i = 1; i < max; i++) {
            if (x % i == 0 and y % i == 0) {
                max_div = i;
            }
        }
        return max_div;
    }

    int lablib3::l33(int x) {
        std::string s = std::to_string(x);
        std::string S = "";
        for (int i = 0; i < s.length(); i++) {
            if ((s[i] - '0')%2==0) {
                S += s[i];
            }
        }
        return std::stoi(S);
    }

    double lablib3::l34(double** A, int n) {
        double sum = 0.0;

        for (int i = 0; i < n; ++i)
        {
            for (int j = i + 1; j < n; ++j)
            {
                if (static_cast<int>(A[i][j]) % 2 != 0)
                {
                    sum += A[i][j];
                }
            }
        }

        return sum;
    }