m1 = document.getElementById('m1');
m2 = document.getElementById('m2');
m3 = document.getElementById('m3');
let timer1;
let timer2;
let timer3;
let flag1 = true;
let flag2 = true;
let flag3 = true;
function Mover1()
{
    if (!flag1)
    {
        flag1 = true;
        clearTimeout(timer1);
    }
    m1.style.display = 'block';
}
function Mover2()
{
    if (!flag2)
    {
        flag2 = true;
        clearTimeout(timer2);
    }
    m2.style.display = 'block';
}
function Mover3()
{
    if (!flag3)
    {
        flag3 = true;
        clearTimeout(timer3);
    }
    m3.style.display = 'block';
}
function Mout1()
{
    flag1 = false;
    timer1 = setTimeout("m1.style.display = 'none'", 1000);
}
function Mout2()
{
    flag2 = false;
    timer2 = setTimeout("m2.style.display = 'none'", 1000);
}
function Mout3()
{
    flag3 = false;
    timer3 = setTimeout("m3.style.display = 'none'", 1000);
}