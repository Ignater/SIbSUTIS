using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace stp1_4._8
{
    internal class Program
    {
        static void Main(string[] args)
        {
            Console.WriteLine("lab 1");
            double[] input = { 0.2, 0.3, 0.4, 0.8 };
            Console.WriteLine("1: " + lablib1.l11(input));

            Console.Write("2: ");
            foreach (double i in lablib1.l12(input, 1))
            {
                Console.Write(i + " ");
            }
            Console.WriteLine();
            Console.WriteLine("3: " + lablib1.l13(16, "AAB1"));
            Console.ReadLine();
        }
    }
}
