import time
import subprocess

url = "http://example.com/"

for i in range(10):
    print(f"Итерация {i + 1}")

    command = f"ab -n 100 -c 10 {url}"
    process = subprocess.Popen(command, shell=True, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    process.wait()

    print(process.stdout.read().decode('utf-8'))