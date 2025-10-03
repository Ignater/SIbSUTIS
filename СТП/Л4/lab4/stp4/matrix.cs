using System;
using System.Collections.Generic;
using System.Linq;
using System.Security.Cryptography.X509Certificates;
using System.Text;
using System.Threading.Tasks;

namespace stp4
{
    public class matrix
    {
        public int[,] matrix_data;
        public matrix(int[,] mat, int x, int y)
        {
            matrix_data = mat;
        }
        public matrix operatorPlus(matrix b)
        {

            int[,] c = new int[b.matrix_data.GetLength(0), matrix_data.GetLength(1)];
            int[,] B = b.matrix_data;
            for (int i = 0; i < B.GetLength(0); i++)
            {
                for (int q = 0; q < B.GetLength(1); q++)
                {
                    c[i, q] = B[i, q] + matrix_data[i, q];
                }
            }
            return new matrix(c, c.GetLength(0), c.GetLength(1));
        }
        public matrix operatorMinus(matrix b)
        {

            int[,] c = new int[b.matrix_data.GetLength(0), matrix_data.GetLength(1)] ;
            int[,] B = b.matrix_data;
            for (int i = 0; i < B.GetLength(0); i++)
            {
                for (int q = 0; q < B.GetLength(1); q++)
                {
                    c[i, q] = matrix_data[i, q] - B[i, q];

                    int t = matrix_data[i, q] - B[i, q];
                    c[i, q] = t;
                    //Console.WriteLine(matrix_data[i, q] + " " + B[i, q] + " " + c[i, q] + " " + t + " ");

                }
            }
            return new matrix(c, c.GetLength(0), c.GetLength(1));
        }
        public matrix operatorMult(matrix b)
        {

            int[,] c = new int[b.matrix_data.GetLength(0), matrix_data.GetLength(1)];
            int[,] B = b.matrix_data;
            for (int i = 0; i < B.GetLength(0); i++)
            {
                for (int q = 0; q < B.GetLength(1); q++)
                {
                    int d = 0;
                    for(int r = 0; r< B.GetLength(0); r++)
                    {
                        
                        d += matrix_data[r, i] * B[q, r];
                    }
                    
                    c[q, i] = d;
                }
            }

            matrix test = new matrix(c, c.GetLength(0), c.GetLength(1));
            return test;
        }

        public bool operatorEq(matrix b)
        {
            bool t = true;
            for (int i = 0; i < matrix_data.GetLength(0); i++)
            {
                for (int q = 0; q < matrix_data.GetLength(1); q++)
                {

                    if (this.matrix_data[i,q] != b.matrix_data[i, q])
                    {
                        t = false; break;
                    }
                }
            }
            return t;
        }

        public matrix operatorTranspose()
        {

            int[,] c = new int[matrix_data.GetLength(1), matrix_data.GetLength(0)];

            for (int i = 0; i < matrix_data.GetLength(0); i++)
            {
                for (int q = 0; q < matrix_data.GetLength(1); q++)
                {


                    c[i, q] = matrix_data[q,i];
                }
            }
            return new matrix(c, c.GetLength(0), c.GetLength(1));
        }

        public int operatorMin()
        {

            int c = matrix_data[0,0];

            for (int i = 0; i < matrix_data.GetLength(0); i++)
            {
                for (int q = 0; q < matrix_data.GetLength(1); q++)
                {
                    if (matrix_data[i,q] < c)
                    {
                        c = matrix_data[i,q];
                    }
                }
            }
            return c;
        }

        public string operatorToString()
        {

            string c = "{";

            for (int i = 0; i < matrix_data.GetLength(0); i++)
            {
                c += "{";
                for (int q = 0; q < matrix_data.GetLength(1); q++)
                {
                    c += matrix_data[i, q];
                    if (q != matrix_data.GetLength(1) - 1)
                    {
                        c += ",";
                    }
                }
                c += "}";
                if (i != matrix_data.GetLength(0) - 1)
                {
                    c += ",";
                    }
            }
            c += "}";
            return c;
        }

        public int operatorIndex(int i, int j)
        {
            return matrix_data [i,j];
        }

        public int operatorSNI()
        {
            return matrix_data.GetLength(0);
        }
        public int operatorSNJ()
        {
            return matrix_data.GetLength(1);
        }

    }
}
