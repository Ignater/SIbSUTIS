q = document.querySelector('#q');
sum = document.querySelector('.sum');
n = 1;
function Sum(element)
{
	parent = element.parentElement;
	p = parent.querySelectorAll('p');
	tr = document.createElement('tr');
	document.querySelector('table').append(tr);
	td = document.createElement('td');
	td.innerHTML = n;
	tr.append(td);
	td = document.createElement('td');
	td.innerHTML = p[0].innerHTML;
	tr.append(td);
	td = document.createElement('td');
	td.innerHTML = p[1].innerHTML;
	tr.append(td);
	td = document.createElement('td');
	img = document.createElement('img');
	img.setAttribute('src', 'img/cross.png');
	img.setAttribute('width', '20px');
	img.setAttribute('onclick', 'del(this)');
	td.append(img);
	tr.append(td);
	q.innerHTML = Number(q.innerHTML) + 1;
	sum.innerHTML = Number(sum.innerHTML.replace(/[a-zа-яё\s]/gi, '')) + Number(p[1].innerHTML.replace(/[a-zа-яё\s]/gi, ''));
	sum.innerHTML += " р."
	n++;
}
function show(element)
{
	if (element.innerHTML == "Седаны")
	{
		document.querySelector('.list1').style.display = "block";
		document.querySelector('.list2').style.display = "none";
		document.querySelector('.list3').style.display = "none";
	}
	else if (element.innerHTML == "Хэтчбеки")
	{
		document.querySelector('.list1').style.display = "none";
		document.querySelector('.list2').style.display = "block";
		document.querySelector('.list3').style.display = "none";
	}
	else if (element.innerHTML == "Кроссоверы")
	{
		document.querySelector('.list1').style.display = "none";
		document.querySelector('.list2').style.display = "none";
		document.querySelector('.list3').style.display = "block";
	}
}
function openlist()
{
	document.querySelector('.spisok').style.display = "block";
	document.querySelector('#body').classList.add('body');
}
function del(element)
{
	parent = element.parentElement.parentElement;
	td = parent.querySelectorAll('td');
	parent.remove();
	sum.innerHTML = Number(sum.innerHTML.replace(/[a-zа-яё\s]/gi, '')) - Number(td[2].innerHTML.replace(/[a-zа-яё\s]/gi, ''));
	q.innerHTML--;
	n--;
}
function Close()
{
	document.querySelector('.spisok').style.display = "none";
	document.querySelector('#body').classList.remove('body');
}