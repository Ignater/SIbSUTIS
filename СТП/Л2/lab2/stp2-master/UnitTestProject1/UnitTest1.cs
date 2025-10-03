using Microsoft.VisualStudio.TestTools.UnitTesting;
using System;
using stp_2;
using System.Collections.Generic;

namespace UnitTestProject1
{
    [TestClass]
    public class UnitTest1
    {
        [TestMethod]
        public void Test11()
        {

            int input1 = 1;
            int input2 = 2;
            int expected = 2;
            int result = lablib2.l21(input1, input2);
            Assert.AreEqual(expected, result);
        }

        [TestMethod]
        public void Test12()
        {

            int input1 = 2;
            int input2 = 1;
            int expected = 2;
            int result = lablib2.l21(input1, input2);
            Assert.AreEqual(expected, result);
        }

        [TestMethod]
        public void Test21()
        {
            double[,] input = new double[3, 3] { { 0.5, 1.2, 2.3 }, { 0, 1, 2.9 }, { 3, 4, 5 } };
            double expected = 5;
            double result = lablib2.l22(input);
            Assert.AreEqual(expected, result);
        }

        [TestMethod]
        public void Test22()
        {
            double[,] input = new double[3, 3] { { 0.5, 6.89, 2.3 }, { 0, 1, 2.9 }, { 3, 4, 5 } };
            double expected = 6.89;
            double result = lablib2.l22(input);
            Assert.AreEqual(expected, result);
        }

        [TestMethod]
        public void Test31()
        {
            double[,] input = new double[3, 3] {
                { 0.5, 6.89, 2.3 },
                { 0,   1,    2.9 },
                { 3,   4,    5 } };
            double expected = 6.89;
            double result = lablib2.l23(input);
            Assert.AreEqual(expected, result);
        }

        [TestMethod]
        public void Test32()
        {
            double[,] input = new double[3, 3] {
                { 0.5, 6.89, 2.3 },
                { 0,   1,    2.9 },
                { 3,   7.5,    5 } };
            double expected = 6.89;
            double result = lablib2.l23(input);
            Assert.AreEqual(expected, result);
        }

    }
}
