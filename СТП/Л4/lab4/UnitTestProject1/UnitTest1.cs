using Microsoft.VisualStudio.TestTools.UnitTesting;
using stp4;
using System;


namespace UnitTestProject1
{
    [TestClass]
    public class UnitTest1
    {
        [TestMethod]
        public void TestMethodPlus()
        {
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
            int[,] intMatrix3 = new int[,]
            {
            {2, 3, 4},
            {6, 7, 8},
            {10, 3, 12}
            };
            matrix t = new matrix(intMatrix1, 3, 3);
            matrix d = new matrix(intMatrix2, 3, 3);
            matrix r = t.operatorPlus(d);
            matrix e = new matrix(intMatrix3, 3, 3);

            for (int i = 0; i < e.matrix_data.GetLength(0); i++)
            {
                for (int j = 0; j < e.matrix_data.GetLength(1); j++)
                {
                    Assert.AreEqual(e.matrix_data[i, j], r.matrix_data[i, j], $"Element mismatch at [{i}, {j}]");
                }
            }
        }


        [TestMethod]
        public void TestMethodMinus()
        {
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
            int[,] intMatrix3 = new int[,]
            {
            {0, 1, 2},
            {2, 3, 4},
            {4, -3, 6}
            };
            matrix t = new matrix(intMatrix1, 3, 3);
            matrix d = new matrix(intMatrix2, 3, 3);
            matrix r = t.operatorMinus(d);
            matrix e = new matrix(intMatrix3, 3, 3);

            for (int i = 0; i < e.matrix_data.GetLength(0); i++)
            {
                for (int j = 0; j < e.matrix_data.GetLength(1); j++)
                {
                    Assert.AreEqual(e.matrix_data[i, j], r.matrix_data[i, j], $"Element mismatch at [{i}, {j}]");
                }
            }
        }

        [TestMethod]
        public void TestMethodMult()
        {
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
            int[,] intMatrix3 = new int[,]
            {
            {12, 7, 18},
            {24, 14, 36},
            {36, 21, 54}
            };
            matrix t = new matrix(intMatrix1, 3, 3);
            matrix d = new matrix(intMatrix2, 3, 3);
            matrix r = t.operatorMult(d);
            matrix e = new matrix(intMatrix3, 3, 3);

            for (int i = 0; i < e.matrix_data.GetLength(0); i++)
            {
                for (int j = 0; j < e.matrix_data.GetLength(1); j++)
                {
                    Assert.AreEqual(e.matrix_data[i, j], r.matrix_data[i, j], $"Element mismatch at [{i}, {j}]");
                }
            }
        }


        [TestMethod]
        public void TestMethodEq1()
        {
            int[,] intMatrix1 = new int[,]
             {
            {1, 2, 3},
            {4, 5, 6},
            {7, 0, 9}
            };
            int[,] intMatrix2 = new int[,]
            {
            {1, 2, 3},
            {4, 5, 6},
            {7, 0, 9}
            };
            matrix t = new matrix(intMatrix1, 3, 3);
            matrix d = new matrix(intMatrix2, 3, 3);
            bool e = true;
            bool r = t.operatorEq(d);
            Assert.AreEqual (e, r);
        }

        [TestMethod]
        public void TestMethodEq2()
        {
            int[,] intMatrix1 = new int[,]
            {
            {1, 2, 3},
            {4, 5, 6},
            {7, 0, 9}
            };
            int[,] intMatrix2 = new int[,]
            {
            {1, 2, 3},
            {4, 5, 2},
            {7, 0, 9}
            };
            matrix t = new matrix(intMatrix1, 3, 3);
            matrix d = new matrix(intMatrix2, 3, 3);
            bool e = false;
            bool r = t.operatorEq(d);
            Assert.AreEqual(e, r);
        }


        [TestMethod]
        public void TestMethodTranspose()
        {
            int[,] intMatrix1 = new int[,]
            {
            {1, 2, 3},
            {4, 5, 6},
            {7, 0, 9}
            };
            int[,] intMatrix2 = new int[,]
            {
            {1, 4, 7},
            {2, 5, 0},
            {3, 6, 9}
            };

            matrix t = new matrix(intMatrix1, 3, 3);
            matrix e = new matrix(intMatrix2, 3, 3);
            matrix r = t.operatorTranspose();


            for (int i = 0; i < e.matrix_data.GetLength(0); i++)
            {
                for (int j = 0; j < e.matrix_data.GetLength(1); j++)
                {
                    Assert.AreEqual(e.matrix_data[i, j], r.matrix_data[i, j], $"Element mismatch at [{i}, {j}]");
                }
            }
        }


        [TestMethod]
        public void TestMethodMin()
        {
            int[,] intMatrix1 = new int[,]
            {
            {5, 2, 3},
            {4, 5, 6},
            {7, 0, 9}
            };


            matrix t = new matrix(intMatrix1, 3, 3);
            int r = t.operatorMin();
            int e = 0;

            Assert.AreEqual(e, r);

        }

        [TestMethod]
        public void TestMethodToString()
        {
            int[,] intMatrix1 = new int[,]
            {
            {2, 3, 4},
            {6, 7, 8},
            {10, 3, 12}
            };

            string e = "{{2,3,4},{6,7,8},{10,3,12}}";
            matrix t = new matrix(intMatrix1, 3, 3);
            string r = t.operatorToString();

            Assert.AreEqual(e, r);

        }
        [TestMethod]
        public void TestMethodIndex()
        {
            int[,] intMatrix1 = new int[,]
            {
            {2, 3, 4},
            {6, 7, 8},
            {10, 3, 12}
            };

            int e = 7;
            matrix t = new matrix(intMatrix1, 3, 3);
            int r = t.operatorIndex(1,1);

            Assert.AreEqual(e, r);

        }

        [TestMethod]
        public void TestMethodSNI()
        {
            int[,] intMatrix1 = new int[,]
            {
            {2, 3, 4},
            {6, 7, 8},
            {10, 3, 12}
            };

            int e = 3;
            matrix t = new matrix(intMatrix1, 3, 3);
            int r = t.operatorSNI();

            Assert.AreEqual(e, r);

        }

        [TestMethod]
        public void TestMethodSNJ()
        {
            int[,] intMatrix1 = new int[,]
            {
            {2, 3, 4},
            {6, 7, 8},
            {10, 3, 12}
            };

            int e = 3;
            matrix t = new matrix(intMatrix1, 3, 3);
            int r = t.operatorSNJ();

            Assert.AreEqual(e, r);

        }

    }
}
