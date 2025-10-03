using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using System.Xml;

namespace stp1_4._8
{
    public class lablib1
    {
        public lablib1() { }

        static public double l11(double[] x)
        {
            double data = 1;
            for (int i = 0; i < x.Length; i++)
            {
                if (i % 2 == 1)
                {
                    data = data * x[i];
                }
            }
            return data;
        }

        static public double[] l12(double[] x, int a)
        {
            double[] data = new double[x.Length];
            for (int i = 0; i < x.Length; i++)
            {
                if (i + a < x.Length)
                {
                    data[i + a] = x[i];
                }
                else
                {
                    data[i + a - x.Length] = x[i];
                }
            }
            return data;
        }

        static public double l13(int b, string s)
        {
            double result = 0;
            double baseValue = 1.0 / b;
            foreach (char c in s)
            {
                int digitValue = 0;
                if (char.IsDigit(c))
                {
                    digitValue = c - '0';
                }
                else if (char.IsLetter(c))
                {
                    char upperChar = char.ToUpper(c);
                    digitValue = upperChar - 'A' + 10;
                }
                result += digitValue * baseValue;
                baseValue /= b;
            }
            return result;
        }
    }
}
