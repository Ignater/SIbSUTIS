using Microsoft.VisualStudio.TestTools.UnitTesting;
using stp1_4._8;
using System.Collections.Generic;
using System;
namespace UnitTestProject1
{
    [TestClass]
    public class TestClass
    {
        [TestMethod]
        public void Test11()
        {
            double[] input = { 0.2, 0.3, 0.4, 0.8 };
            double expected = 0.24;
            double result = lablib1.l11(input);
            Assert.AreEqual(expected, result);
        }

        [TestMethod]
        public void Test12()
        {
            double[] input = { 0.2, 0.3, 0.4, 1 };
            double expected = 0.3;
            double result = lablib1.l11(input);
            Assert.AreEqual(expected, result);
        }
        [TestMethod]
        public void Test21()
        {
            double[] input = { 0.2, 0.3, 0.4, 0.8 };
            double[] expected = { 0.8, 0.2, 0.3, 0.4 };
            double[] result = lablib1.l12(input, 1);
            CollectionAssert.AreEqual(expected, result, Comparer<double>.Create((x, y) => Math.Abs(x - y) < 0.000001 ? 0 : 1));
        }
        [TestMethod]
        public void Test22()
        {
            double[] input = { 0.2, 0.3, 0.4, 0.8 };
            double[] expected = { 0.4, 0.8, 0.2, 0.3 };
            double[] result = lablib1.l12(input, 2);
            CollectionAssert.AreEqual(expected, result, Comparer<double>.Create((x, y) => Math.Abs(x - y) < 0.000001 ? 0 : 1));
        }

        [TestMethod]
        public void Test31()
        {
            string input2 = "AAB1";
            int input1 = 16;
            double expected = 0.666763305664063;
            double result = lablib1.l13(input1, input2);
            double tolerance = 0.000000000000001;
            Assert.AreEqual(expected, result, tolerance);
        }
        [TestMethod]
        public void Test32()
        {
            string input2 = "0011";
            int input1 = 2;
            double expected = 0.1875;
            double result = lablib1.l13(input1, input2);
            Assert.AreEqual(expected, result);
        }
    }
}