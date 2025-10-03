JavaScript: start = document.getElementById('start');
stop = document.getElementById('stop');
faster = document.getElementById('faster');
slower = document.getElementById('slower');
image = document.getElementById('gif');
stop.disabled = true;
faster.disabled = true;
slower.disabled = true;
let i = 1;
let sec = 200;
let timer;
function img() {
    i++;
    let img = "gifs/s" + i + ".gif";
    image.src = img;
    if (i == 12)
        i = 1;
}
start.onclick = function pusk() {
    timer = window.setInterval(img, sec);
    start.disabled = true;
    stop.disabled = false;
    slower.disabled = false;
    faster.disabled = false;
}
stop.onclick = function pause() {
    clearInterval(timer);
    start.disabled = false;
    stop.disabled = true;
    slower.disabled = true;
    faster.disabled = true;
}
faster.onclick = function faster() {
    clearInterval(timer);
    sec -= 20;
    if (sec < 20)
        sec = 20;
    timer = setInterval(img, sec);
    i = Math.floor(Math.random() * 4);
    if (i == 0) {
        this.style.background = "red";
    }
    if (i == 1) {
        this.style.background = "yellow";
    }
    if (i == 2) {
        this.style.background = "green";
    }
    if (i == 3) {
        this.style.background = "blue";
    }
}
slower.onclick = function slower() {
    clearInterval(timer);
    sec += 20;
    if (sec > 400)
        sec = 400;
    timer = setInterval(img, sec);
}