gif = document.getElementById('gif');
n = document.getElementById("n");
factorial = document.getElementById("factorial");
anlge = document.getElementById("angle");
speed = document.getElementById("speed");
x = document.getElementById("x");
y = document.getElementById("y");
let i = 1;
timer = window.setInterval(gif1, 2000);
angle.value = 0;
speed.value = 1;
x.value = 0;
y.value = 0;
cos.value = 1;
sin.value = 0;
let radian = 57.2958;
function gif1()
{
	gif.src = "gifs/fac" + (i + 1) + ".gif";
	i = (i + 1) % 6;
}
function load()
{
    let num = n.value;
    let f = 1;
    if (num > 170)
        factorial.value = "Слишком большое число";
    else
    {
        while (num > 1)
        {
            f *= num;
            num--;
        }
        factorial.value = f;
    }
}
function movement()
{
    let X = x.value;
    let Y = y.value;
    let Speed = speed.value;
    cos.value = Math.cos(angle.value / radian);
    sin.value = Math.sin(angle.value / radian);
    x.value = Number(X) + Speed * cos.value;
    y.value = Number(Y) + Speed * sin.value;
}