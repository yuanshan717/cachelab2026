/*
请注意，你的代码不能出现任何 int/short/char/float/double/auto 等局部变量/函数传参，我们仅允许使用 reg 定义的寄存器变量。
其中 reg 等价于一个 int。

你不能自己申请额外的内存，即不能使用 new/malloc，作为补偿我们传入了一段 buffer，大小为 BUFFER_SIZE = 64，你可以视情况使用。

我们的数组按照 A, B, C, buffer 的顺序在内存上连续紧密排列，且 &A = 0x30000000（这是模拟的设定，不是 A 的真实地址）

如果你需要以更自由的方式访问内存，你可以以相对 A 的方式访问，比如 A[100]，用 *(0x30000000) 是无法访问到的。

如果你有定义常量的需求（更严谨的说法是，你想定义的是汇编层面的立即数，不应该占用寄存器），请参考下面这种方式使用宏定义来完成。
*/

#include "cachelab.h"

#define m case0_m
#define n case0_n
#define p case0_p

// 我们用这个 2*2*2 的矩阵乘法来演示寄存器是怎么被分配的
void gemm_case0(ptr_reg A, ptr_reg B, ptr_reg C, ptr_reg buffer)
{ // allocate 0 1 2 3
  for (reg i = 0; i < m; ++i)
  { // allocate 4
    for (reg j = 0; j < p; ++j)
    {               // allocate 5
      reg tmpc = 0; // allocate 6
      for (reg k = 0; k < n; ++k)
      {                          // allocate 7
        reg tmpa = A[i * n + k]; // allocate 8
        reg tmpb = B[k * p + j]; // allocate 9
        tmpc += tmpa * tmpb;
      } // free 9 8
      // free 7
      C[i * p + j] = tmpc;
    } // free 6
    // free 5
  }
  // free 4
} // free 3 2 1 0

#undef m
#undef n
#undef p

#define m case1_m
#define n case1_n
#define p case1_p

void gemm_case1(ptr_reg A, ptr_reg B, ptr_reg C, ptr_reg buffer)
{
    for (reg ii = 0; ii < m; ii += 4)
  {
    for (reg jj = 0; jj < p; jj += 4)
    {
      reg c00 = 0, c01 = 0, c02 = 0, c03 = 0;
      reg c10 = 0, c11 = 0, c12 = 0, c13 = 0;
      reg c20 = 0, c21 = 0, c22 = 0, c23 = 0;
      reg c30 = 0, c31 = 0, c32 = 0, c33 = 0;
      for (reg k = 0; k < n; ++k)
      {
        reg a0 = A[(ii + 0) * n + k];
        reg a1 = A[(ii + 1) * n + k];
        reg a2 = A[(ii + 2) * n + k];
        reg a3 = A[(ii + 3) * n + k];
        reg b0 = B[k * p + (jj + 0)];
        reg b1 = B[k * p + (jj + 1)];
        reg b2 = B[k * p + (jj + 2)];
        reg b3 = B[k * p + (jj + 3)];

        c00 += a0 * b0; c01 += a0 * b1; c02 += a0 * b2; c03 += a0 * b3;
        c10 += a1 * b0; c11 += a1 * b1; c12 += a1 * b2; c13 += a1 * b3;
        c20 += a2 * b0; c21 += a2 * b1; c22 += a2 * b2; c23 += a2 * b3;
        c30 += a3 * b0; c31 += a3 * b1; c32 += a3 * b2; c33 += a3 * b3;
      }

      C[(ii + 0) * p + (jj + 0)] = c00;
      C[(ii + 0) * p + (jj + 1)] = c01;
      C[(ii + 0) * p + (jj + 2)] = c02;
      C[(ii + 0) * p + (jj + 3)] = c03;
      C[(ii + 1) * p + (jj + 0)] = c10;
      C[(ii + 1) * p + (jj + 1)] = c11;
      C[(ii + 1) * p + (jj + 2)] = c12;
      C[(ii + 1) * p + (jj + 3)] = c13;
      C[(ii + 2) * p + (jj + 0)] = c20;
      C[(ii + 2) * p + (jj + 1)] = c21;
      C[(ii + 2) * p + (jj + 2)] = c22;
      C[(ii + 2) * p + (jj + 3)] = c23;
      C[(ii + 3) * p + (jj + 0)] = c30;
      C[(ii + 3) * p + (jj + 1)] = c31;
      C[(ii + 3) * p + (jj + 2)] = c32;
      C[(ii + 3) * p + (jj + 3)] = c33;
    }
  }
}


#undef m
#undef n
#undef p

#define m case2_m
#define n case2_n
#define p case2_p

void gemm_case2(ptr_reg A, ptr_reg B, ptr_reg C, ptr_reg buffer)
{
   for (reg ii = 0; ii < m; ii += 4)
  {
    for (reg jj = 0; jj < p; jj += 4)
    {
      reg c00 = 0, c01 = 0, c02 = 0, c03 = 0;
      reg c10 = 0, c11 = 0, c12 = 0, c13 = 0;
      reg c20 = 0, c21 = 0, c22 = 0, c23 = 0;
      reg c30 = 0, c31 = 0, c32 = 0, c33 = 0;
      for (reg k = 0; k < n; ++k)
      {
        reg a0 = A[(ii + 0) * n + k];
        reg a1 = A[(ii + 1) * n + k];
        reg a2 = A[(ii + 2) * n + k];
        reg a3 = A[(ii + 3) * n + k];
        reg b0 = B[k * p + (jj + 0)];
        reg b1 = B[k * p + (jj + 1)];
        reg b2 = B[k * p + (jj + 2)];
        reg b3 = B[k * p + (jj + 3)];
        c00 += a0 * b0; c01 += a0 * b1; c02 += a0 * b2; c03 += a0 * b3;
        c10 += a1 * b0; c11 += a1 * b1; c12 += a1 * b2; c13 += a1 * b3;
        c20 += a2 * b0; c21 += a2 * b1; c22 += a2 * b2; c23 += a2 * b3;
        c30 += a3 * b0; c31 += a3 * b1; c32 += a3 * b2; c33 += a3 * b3;
      }
      C[(ii + 0) * p + (jj + 0)] = c00;
      C[(ii + 0) * p + (jj + 1)] = c01;
      C[(ii + 0) * p + (jj + 2)] = c02;
      C[(ii + 0) * p + (jj + 3)] = c03;
      C[(ii + 1) * p + (jj + 0)] = c10;
      C[(ii + 1) * p + (jj + 1)] = c11;
      C[(ii + 1) * p + (jj + 2)] = c12;
      C[(ii + 1) * p + (jj + 3)] = c13;
      C[(ii + 2) * p + (jj + 0)] = c20;
      C[(ii + 2) * p + (jj + 1)] = c21;
      C[(ii + 2) * p + (jj + 2)] = c22;
      C[(ii + 2) * p + (jj + 3)] = c23;
      C[(ii + 3) * p + (jj + 0)] = c30;
      C[(ii + 3) * p + (jj + 1)] = c31;
      C[(ii + 3) * p + (jj + 2)] = c32;
      C[(ii + 3) * p + (jj + 3)] = c33;
    }
  }
}


#undef m
#undef n
#undef p

#define m case3_m
#define n case3_n
#define p case3_p

void gemm_case3(ptr_reg A, ptr_reg B, ptr_reg C, ptr_reg /*buffer*/)
{
  for (reg jj = 0; jj < p; jj += 7)
  {
    reg columns = p - jj;
    if (columns > 7) columns = 7;

    for (reg ii = 0; ii < m; ii += 3)
    {
      reg c00=0, c01=0, c02=0, c03=0, c04=0, c05=0, c06=0;
      reg c10=0, c11=0, c12=0, c13=0, c14=0, c15=0, c16=0;
      reg c20=0, c21=0, c22=0, c23=0, c24=0, c25=0, c26=0;

      reg a0, a1, a2;
      reg b;

      reg step = (ii % 6 == 0) ? 1 : -1;

      if (step == 1)
      {
        for (reg k = 0; k < n; ++k)
        {
          a0 = A[(ii + 0) * n + k];
          a1 = (ii + 1 < m) ? A[(ii + 1) * n + k] : 0;
          a2 = (ii + 2 < m) ? A[(ii + 2) * n + k] : 0;

          b = B[k * p + jj + 0]; c00 += a0 * b; c10 += a1 * b; c20 += a2 * b;
          if (columns > 1) { b = B[k * p + jj + 1]; c01 += a0 * b; c11 += a1 * b; c21 += a2 * b; }
          if (columns > 2) { b = B[k * p + jj + 2]; c02 += a0 * b; c12 += a1 * b; c22 += a2 * b; }
          if (columns > 3) { b = B[k * p + jj + 3]; c03 += a0 * b; c13 += a1 * b; c23 += a2 * b; }
          if (columns > 4) { b = B[k * p + jj + 4]; c04 += a0 * b; c14 += a1 * b; c24 += a2 * b; }
          if (columns > 5) { b = B[k * p + jj + 5]; c05 += a0 * b; c15 += a1 * b; c25 += a2 * b; }
          if (columns > 6) { b = B[k * p + jj + 6]; c06 += a0 * b; c16 += a1 * b; c26 += a2 * b; }
        }
      }
      else
      {
        for (reg k = n - 1; k >= 0; --k)
        {
          a0 = A[(ii + 0) * n + k];
          a1 = (ii + 1 < m) ? A[(ii + 1) * n + k] : 0;
          a2 = (ii + 2 < m) ? A[(ii + 2) * n + k] : 0;

          b = B[k * p + jj + 0]; c00 += a0 * b; c10 += a1 * b; c20 += a2 * b;
          if (columns > 1) { b = B[k * p + jj + 1]; c01 += a0 * b; c11 += a1 * b; c21 += a2 * b; }
          if (columns > 2) { b = B[k * p + jj + 2]; c02 += a0 * b; c12 += a1 * b; c22 += a2 * b; }
          if (columns > 3) { b = B[k * p + jj + 3]; c03 += a0 * b; c13 += a1 * b; c23 += a2 * b; }
          if (columns > 4) { b = B[k * p + jj + 4]; c04 += a0 * b; c14 += a1 * b; c24 += a2 * b; }
          if (columns > 5) { b = B[k * p + jj + 5]; c05 += a0 * b; c15 += a1 * b; c25 += a2 * b; }
          if (columns > 6) { b = B[k * p + jj + 6]; c06 += a0 * b; c16 += a1 * b; c26 += a2 * b; }
        }
      }

      C[(ii + 0) * p + jj + 0] = c00;
      if (columns > 1) C[(ii + 0) * p + jj + 1] = c01;
      if (columns > 2) C[(ii + 0) * p + jj + 2] = c02;
      if (columns > 3) C[(ii + 0) * p + jj + 3] = c03;
      if (columns > 4) C[(ii + 0) * p + jj + 4] = c04;
      if (columns > 5) C[(ii + 0) * p + jj + 5] = c05;
      if (columns > 6) C[(ii + 0) * p + jj + 6] = c06;

      if (ii + 1 < m) {
        C[(ii + 1) * p + jj + 0] = c10;
        if (columns > 1) C[(ii + 1) * p + jj + 1] = c11;
        if (columns > 2) C[(ii + 1) * p + jj + 2] = c12;
        if (columns > 3) C[(ii + 1) * p + jj + 3] = c13;
        if (columns > 4) C[(ii + 1) * p + jj + 4] = c14;
        if (columns > 5) C[(ii + 1) * p + jj + 5] = c15;
        if (columns > 6) C[(ii + 1) * p + jj + 6] = c16;
      }

      if (ii + 2 < m) {
        C[(ii + 2) * p + jj + 0] = c20;
        if (columns > 1) C[(ii + 2) * p + jj + 1] = c21;
        if (columns > 2) C[(ii + 2) * p + jj + 2] = c22;
        if (columns > 3) C[(ii + 2) * p + jj + 3] = c23;
        if (columns > 4) C[(ii + 2) * p + jj + 4] = c24;
        if (columns > 5) C[(ii + 2) * p + jj + 5] = c25;
        if (columns > 6) C[(ii + 2) * p + jj + 6] = c26;
      }
    }
  }
}
#undef m
#undef n
#undef p