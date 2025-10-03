using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;
using stp_2;

namespace DebugProject
{
    internal class Program
    {
        static void Main(string[] args)
        {
            double[,] input = new double[3, 3] {
                { 0.5, 6.89, 2.3 },
                { 0,   1,    2.9 },
                { 3,   4,    5 } };
            Console.WriteLine(lablib2.l23(input));
            Console.ReadLine();
        }
    }
}
