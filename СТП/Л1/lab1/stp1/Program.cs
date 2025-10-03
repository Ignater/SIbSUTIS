using stp1;

// See https://aka.ms/new-console-template for more information
Console.WriteLine("lab 1");

Console.WriteLine("1: " + lab1lib.l11([0.2, 0.3, 0.4, 0.8]));

Console.Write("2: ");
foreach(double i in lab1lib.l12([0.2, 0.3, 0.4, 0.8], 1))
{
    Console.Write(i + " ");
}
Console.WriteLine();
Console.WriteLine("3: " + lab1lib.l13(16, "AAB1"));