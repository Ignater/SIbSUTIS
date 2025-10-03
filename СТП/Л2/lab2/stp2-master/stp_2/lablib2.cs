using System;
using System.Collections.Generic;
using System.Linq;
using System.Runtime.Remoting;
using System.Text;
using System.Threading.Tasks;

namespace stp_2
{
    public class lablib2
    {
        static public int l21(int a, int b)
        {
            if (a > b)
            {
                return a;
            } else
            {
                return b;
            }
        }

        static public double l22(double[,] input)
        {
            double max = input[0, 0];
            foreach (double i in input)
            {
                if (i > max)
                {
                    max = i;
                }
            }
            return max;
        }

        static public double l23(double[,] input)
        {
            double max = input[0, 0];
            for(int i = 0; i<input.GetUpperBound(0) + 1; i++)
            {
                for (int x = input.GetUpperBound(1) - i; x >= 0; x--)
                {
                    Console.Write(input[i, x] + " ");
                    if (input[i, x] > max)
                    {
                        max = input[i, x];
                    }
                }
            }
            return max;
        }
    }
}
