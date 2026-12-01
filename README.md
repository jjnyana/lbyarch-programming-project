# x86-to-C interface programming project

**Execution Time** <br>
  Each size was timed over 30 trials. The values are the average time of one call to the assembly function.

| Image Size | Pixels | Correctness Check | Average Execution Time (ms) |
| --- | --- | --- | --- |
| 10 x 10 | 100 | PASSED | 0.000447 |
| 100 x 100 | 10000 | PASSED | 0.044732 |
| 1000 x 1000 | 1000000 | PASSED |  4.279539 |

**Performance Analysis** <br>
  The execution time grows with the number of pixels. It can be noticed that from 10 x 10 to 100 x 100, took about 100 times longer. Also from 100 x 100 to 1000 x 1000, execution time was also almost 100 times longer. This is expected because the function has a single loop that does the same work for every pixel.

**Program Output** <br>
<img width="1466" height="683" alt="e6ed319d-ef7a-415a-9cdb-951f3dd9fe9f" src="https://github.com/user-attachments/assets/40d75384-b81a-44e0-b93f-ccabc1b2443a" />

**Video Demo** <br>
To be filmed
