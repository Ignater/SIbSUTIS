using Microsoft.VisualStudio.TestTools.UnitTesting;
using stp8;
using System;

namespace stp8.Tests
{
    [TestClass]
    public class TProcTests
    {
        [TestMethod]
        public void TestConstructor()
        {
            var proc = new Proc<int>();
            Assert.AreEqual(EOperation.None, proc.Operation);
            Assert.AreEqual(EFunction.None, proc.Function);
            Assert.AreEqual(0, proc.Lop_Res);
            Assert.AreEqual(0, proc.Rop);
        }

        [TestMethod]
        public void TestOperationClear()
        {
            var proc = new Proc<int>();
            proc.OperationSet(1); // Set to Add
            proc.OperationClear();
            Assert.AreEqual(EOperation.None, proc.Operation);
        }

        [TestMethod]
        public void TestOperationRun_Add()
        {
            var proc = new Proc<int>(5, 3);
            proc.OperationSet(1); // Set to Add
            proc.OperationRun();
            Assert.AreEqual(8, proc.Lop_Res);
        }

        [TestMethod]
        public void TestOperationRun_Sub()
        {
            var proc = new Proc<int>(5, 3);
            proc.OperationSet(2); // Set to Sub
            proc.OperationRun();
            Assert.AreEqual(2, proc.Lop_Res);
        }

        [TestMethod]
        public void TestOperationRun_Mul()
        {
            var proc = new Proc<int>(5, 3);
            proc.OperationSet(3); // Set to Mul
            proc.OperationRun();
            Assert.AreEqual(15, proc.Lop_Res);
        }

        [TestMethod]
        public void TestOperationRun_Div()
        {
            var proc = new Proc<int>(6, 3);
            proc.OperationSet(4); // Set to Div
            proc.OperationRun();
            Assert.AreEqual(2, proc.Lop_Res);
        }


        [TestMethod]
        public void TestFunctionClear()
        {
            var proc = new Proc<int>();
            proc.FunctionSet(1); // Set to Rev
            proc.FunctionClear();
            Assert.AreEqual(EFunction.None, proc.Function);
        }

        [TestMethod]
        public void TestFunctionRun_Rev()
        {
            var proc = new Proc<double>(0, 2.0);
            proc.FunctionSet(1); // Set to Rev
            proc.FunctionRun();
            Assert.AreEqual(0.5, proc.Rop);
        }

        [TestMethod]
        public void TestFunctionRun_Sqr()
        {
            var proc = new Proc<int>(0, 3);
            proc.FunctionSet(2); // Set to Sqr
            proc.FunctionRun();
            Assert.AreEqual(9, proc.Rop);
        }

        [TestMethod]
        public void TestLop_Res_Set()
        {
            var proc = new Proc<int>();
            proc.Lop_Res_Set(10);
            Assert.AreEqual(10, proc.Lop_Res);
        }

        [TestMethod]
        public void TestRop_Set()
        {
            var proc = new Proc<int>();
            proc.Rop_Set(5);
            Assert.AreEqual(5, proc.Rop);
        }

        [TestMethod]
        public void TestReSet()
        {
            var proc = new Proc<int>(10, 5);
            proc.ReSet();
            Assert.AreEqual(0, proc.Lop_Res);
            Assert.AreEqual(0, proc.Rop);
        }

        [TestMethod]
        public void TestRetLop_Res()
        {
            var proc = new Proc<int>(10, 5);
            string result = proc.RetLop_Res();
            Assert.AreEqual("10", result);
        }

        [TestMethod]
        public void TestRetTLop_Res()
        {
            var proc = new Proc<int>(10, 5);
            int result = proc.RetTLop_Res();
            Assert.AreEqual(10, result);
        }

        [TestMethod]
        public void TestRetRop()
        {
            var proc = new Proc<int>(10, 5);
            string result = proc.RetRop();
            Assert.AreEqual("5", result);
        }

        [TestMethod]
        public void TestRetTRop()
        {
            var proc = new Proc<int>(10, 5);
            int result = proc.RetTRop();
            Assert.AreEqual(5, result);
        }

        [TestMethod]
        public void TestEquals()
        {
            var proc1 = new Proc<int>(10, 5);
            var proc2 = new Proc<int>(10, 5);
            var proc3 = new Proc<int>(10, 6);
            Assert.IsTrue(proc1.Equals(proc2));
            Assert.IsFalse(proc1.Equals(proc3));
        }
    }
}