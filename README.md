# x86-to-C interface programming project

**Program Implementation**
| File | Role |
| --- | --- |
| asmmain.asm | imgCvtGrayIntToDouble(), which converts each pixel using scalar SIMD |
| cmain.c | 	Sets up the input, allocates memory, calls the assembly function, prints the output, checks correctness and times the function |

*The assembly function processes one pixel at a time: ```movzx``` loads the byte, ```cvtsi2sd``` converts it to a double, ```divsd``` divides it by 255.0 and ```movsd``` stores the result. It uses the xmm0 register.*
<br>
<br>

**Execution Time** <br>
  Each size was timed over 30 trials. The values are the average time of one call to the assembly function.

| Image Size | Pixels | Correctness Check | Average Execution Time (ms) |
| --- | --- | --- | --- |
| 10 x 10 | 100 | PASSED | 0.000452 |
| 100 x 100 | 10000 | PASSED | 0.046408 |
| 1000 x 1000 | 1000000 | PASSED |  4.696027 |
<br>

**Performance Analysis** <br>
  The execution time grows with the number of pixels. It can be noticed that from 10 x 10 to 100 x 100, took about 100 times longer. Also from 100 x 100 to 1000 x 1000, execution time was also about 100 times longer. This is expected because the function has a single loop that does the same work for every pixel.
<br>

**Program Output** <br>
<img width="1472" height="542" alt="42c06432-24e7-417f-9f1e-28ace9e08baa" src="https://github.com/user-attachments/assets/dae38ee3-8802-4494-b3dd-8a9afe48391f" />
<br>

**Video Demo** <br>
Google Drive Link:
(https://drive.google.com/file/d/10LJ8WOo3iJUPN-5jG1FnVX4KSfv39wNI/view?usp=sharing)

**Video Demo** <br>
Varela, Maxine <br>
Yana, Jeon <br>
S30B
