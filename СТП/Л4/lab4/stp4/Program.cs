using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace stp4
{
    internal class Program
    {
        static void Main(string[] args)
        {
            Console.WriteLine("a");
            int[,] intMatrix1 = new int[,]
               {
            {1, 2, 3},
            {4, 5, 6},
            {7, 0, 9}
               };
            int[,] intMatrix2 = new int[,]
   {
            {1, 1, 1},
            {2, 2, 2},
            {3, 3, 3}
   };
            matrix test = new matrix(intMatrix1, 3, 3);
            matrix test2 = new matrix(intMatrix2, 3, 3);
            matrix test3 = test.operatorPlus(test2);
            Console.WriteLine("+ " + test3.operatorToString());



            bool t = test.operatorEq(test2);
            Console.WriteLine("= " + t);


            matrix test5 = test.operatorMinus(test2);
            Console.WriteLine("- " + test5.operatorToString());
            matrix test6 = test.operatorMult(test2);
            Console.WriteLine("* " + test6.operatorToString());
            matrix test7 = test.operatorTranspose();
            Console.WriteLine("t " + test7.operatorToString());
            int test4 = test.operatorMin();
            Console.WriteLine("min: " + test4);





            Console.ReadLine();

        }
    }
}
