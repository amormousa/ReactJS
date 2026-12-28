# 2D Transformation -- Rotation & Reflection

## Common Given Data

-   Original point: (A=(4,5))
-   Rotation center: (B=(1,2))
-   Rotation angle: (`\theta=90`{=tex}\^`\circ`{=tex})
-   Rotation direction: Counterclockwise (عكس عقارب الساعة)

------------------------------------------------------------------------

# Problem 1: Rotation → Reflection

**Required transformations:** 1. Rotate point A by 90° around point B.
2. Reflect the resulting point around the X-axis.

## Step 1: Shift B to the Origin (M1)

\[ M_1=
```{=tex}
\begin{bmatrix}
1&0&-1\\
0&1&-2\\
0&0&1
\end{bmatrix}
```
\]

## Step 2: Rotation by 90° (M2)

\[
`\cos 90`{=tex}^`\circ=0`{=tex},`\qquad `{=tex}`\sin 90`{=tex}^`\circ=1`{=tex}
\]

\[ M_2=
```{=tex}
\begin{bmatrix}
0&-1&0\\
1&0&0\\
0&0&1
\end{bmatrix}
```
\]

## Step 3: Shift Back (M3)

\[ M_3=
```{=tex}
\begin{bmatrix}
1&0&1\\
0&1&2\\
0&0&1
\end{bmatrix}
```
\]

## Step 4: Calculate M3 × M2

\[ M_3M_2=
```{=tex}
\begin{bmatrix}
1&0&1\\
0&1&2\\
0&0&1
\end{bmatrix}
\begin{bmatrix}
0&-1&0\\
1&0&0\\
0&0&1
\end{bmatrix}
```
=
```{=tex}
\begin{bmatrix}
0&-1&1\\
1&0&2\\
0&0&1
\end{bmatrix}
```
\]

## Step 5: Multiply the Result by M1

\[ (M_3M_2)M_1=
```{=tex}
\begin{bmatrix}
0&-1&1\\
1&0&2\\
0&0&1
\end{bmatrix}
\begin{bmatrix}
1&0&-1\\
0&1&-2\\
0&0&1
\end{bmatrix}
```
=
```{=tex}
\begin{bmatrix}
0&-1&3\\
1&0&1\\
0&0&1
\end{bmatrix}
```
\]

## Step 6: Multiply by A

\[ A=
```{=tex}
\begin{bmatrix}
4\\5\\1
\end{bmatrix}
```
\]

\[ Q=
```{=tex}
\begin{bmatrix}
0&-1&3\\
1&0&1\\
0&0&1
\end{bmatrix}
\begin{bmatrix}
4\\5\\1
\end{bmatrix}
```
=
```{=tex}
\begin{bmatrix}
-2\\5\\1
\end{bmatrix}
```
\]

**After Rotation (drop the homogeneous 1):**

\[ `\boxed{A'=(-2,5)}`{=tex} \]

## Step 7: Reflection Around the X-axis

\[ M_R=
```{=tex}
\begin{bmatrix}
1&0&0\\
0&-1&0\\
0&0&1
\end{bmatrix}
```
\]

\[ A''=M_R
```{=tex}
\begin{bmatrix}
-2\\5\\1
\end{bmatrix}
```
=
```{=tex}
\begin{bmatrix}
-2\\-5\\1
\end{bmatrix}
```
\]

**Final Answer -- Problem 1:**

\[ `\boxed{A''=(-2,-5)}`{=tex} \]

**Final matrix order:**

\[ `\boxed{New\ Point=M_R\,M_3\,M_2\,M_1\,A}`{=tex} \]

------------------------------------------------------------------------

# Problem 2: Reflection → Rotation

**Required transformations:** 1. Reflect point A around the X-axis. 2.
Rotate the resulting point by 90° around point B.

## Step 1: Reflection Around the X-axis

\[ M_R=
```{=tex}
\begin{bmatrix}
1&0&0\\
0&-1&0\\
0&0&1
\end{bmatrix}
```
\]

\[ A=
```{=tex}
\begin{bmatrix}
4\\5\\1
\end{bmatrix}
```
\]

\[ A_1=M_R A=
```{=tex}
\begin{bmatrix}
4\\-5\\1
\end{bmatrix}
```
\]

**After Reflection:**

\[ `\boxed{A_1=(4,-5)}`{=tex} \]

## Step 2: Shift B to the Origin (M1)

\[ M_1=
```{=tex}
\begin{bmatrix}
1&0&-1\\
0&1&-2\\
0&0&1
\end{bmatrix}
```
\]

## Step 3: Rotation by 90° (M2)

\[ M_2=
```{=tex}
\begin{bmatrix}
0&-1&0\\
1&0&0\\
0&0&1
\end{bmatrix}
```
\]

## Step 4: Shift Back (M3)

\[ M_3=
```{=tex}
\begin{bmatrix}
1&0&1\\
0&1&2\\
0&0&1
\end{bmatrix}
```
\]

## Step 5: Calculate M3 × M2

\[ M_3M_2=
```{=tex}
\begin{bmatrix}
1&0&1\\
0&1&2\\
0&0&1
\end{bmatrix}
\begin{bmatrix}
0&-1&0\\
1&0&0\\
0&0&1
\end{bmatrix}
```
=
```{=tex}
\begin{bmatrix}
0&-1&1\\
1&0&2\\
0&0&1
\end{bmatrix}
```
\]

## Step 6: Multiply the Result by M1

\[ (M_3M_2)M_1=
```{=tex}
\begin{bmatrix}
0&-1&1\\
1&0&2\\
0&0&1
\end{bmatrix}
\begin{bmatrix}
1&0&-1\\
0&1&-2\\
0&0&1
\end{bmatrix}
```
=
```{=tex}
\begin{bmatrix}
0&-1&3\\
1&0&1\\
0&0&1
\end{bmatrix}
```
\]

## Step 7: Multiply by the Reflected Point A1

\[ A_1=
```{=tex}
\begin{bmatrix}
4\\-5\\1
\end{bmatrix}
```
\]

\[ Q=
```{=tex}
\begin{bmatrix}
0&-1&3\\
1&0&1\\
0&0&1
\end{bmatrix}
\begin{bmatrix}
4\\-5\\1
\end{bmatrix}
```
=
```{=tex}
\begin{bmatrix}
8\\5\\1
\end{bmatrix}
```
\]

**Final Answer -- Problem 2:**

\[ `\boxed{A'=(8,5)}`{=tex} \]

**Final matrix order:**

\[ `\boxed{New\ Point=M_3\,M_2\,M_1\,M_R\,A}`{=tex} \]

------------------------------------------------------------------------

# Final Summary

  Item                    Problem 1                  Problem 2
  ----------------------- -------------------------- --------------------------
  First operation         Rotation 90° around B      Reflection around X-axis
  Second operation        Reflection around X-axis   Rotation 90° around B
  Original point          (4, 5)                     (4, 5)
  Rotation center         (1, 2)                     (1, 2)
  After first operation   (-2, 5)                    (4, -5)
  Final result            **(-2, -5)**               **(8, 5)**

## Important Exam Notes

### Rotation around a point B (not the origin)

1.  **M1:** Shift B to the origin.
2.  **M2:** Rotate around the origin.
3.  **M3:** Shift back.

### Rotation matrix (90° counterclockwise)

\[
```{=tex}
\begin{bmatrix}
0&-1&0\\
1&0&0\\
0&0&1
\end{bmatrix}
```
\]

### Reflection matrix around the X-axis

\[
```{=tex}
\begin{bmatrix}
1&0&0\\
0&-1&0\\
0&0&1
\end{bmatrix}
```
\]

### Matrix multiplication order

The last transformation is placed on the left, while the first
transformation is placed on the right:

\[ M\_{`\text{final}`{=tex}}=
M\_{`\text{last}`{=tex}}`\times`{=tex}`\cdots`{=tex}`\times `{=tex}M\_{`\text{first}`{=tex}}
\]

**Remember:** Changing the order of transformations changes the final
result because matrix multiplication is not commutative.
