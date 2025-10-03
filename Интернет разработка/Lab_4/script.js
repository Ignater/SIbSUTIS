image1 = document.getElementById('image1');
image2 = document.getElementById('image2');

let i = 0;
start = document.getElementById('but');
let temp;
let flag = true;
let timer;

start.onclick = function set_image() {

	i = Math.floor(Math.random()*4);
	if(i == 0){
		this.style.background = "red";
	}
	if(i == 1){
		this.style.background = "yellow";
	}
	if(i == 2){
		this.style.background = "green";
	}
	if(i == 3){
		this.style.background = "blue";
	}

	console.log(i);

	if (flag) {
		flag = false;
		timer = window.setInterval(tim, 300);
	}else {
		flag = true;
		window.clearInterval(timer);
	}		
}
function tim() {
	temp = image1.src;
	image1.src = image2.src;
	image2.src = temp;
}
