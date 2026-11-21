# **Transformations**



Vector and matrix math is essential for translating, resizing and rotating objects in graphics programming. In order to perform these transformations, an identity matrix is required.



**EXAMPLE OF IDENTITY MATRIX**

```math
I_4 =
\begin{bmatrix}
1 & 0 & 0 & 0 \\
0 & 1 & 0 & 0 \\
0 & 0 & 1 & 0 \\
0 & 0 & 0 & 1
\end{bmatrix}
```

When making transformations in 3D space there must be a 4x4 identity matrix and a vector of 4 elements. That fourth coordinate is known as a homogeneous coordinate (w), in which to get the 3D space of a homogeneous vector the xyz values must be divided by the w coordinate. Additionally, the purpose of this coordinate is for the translation.



**EXAMPLE OF TRANSLATION**


```math
\begin{bmatrix}
1 & 0 & 0 & t_x \\
0 & 1 & 0 & t_y \\
0 & 0 & 1 & t_z \\
0 & 0 & 0 & 1
\end{bmatrix}
\begin{bmatrix}
x \\ y \\ z \\ 1
\end{bmatrix}
=
\begin{bmatrix}
x + t_x \\
y + t_y \\
z + t_z \\
1
\end{bmatrix}
```



# **Putting Concepts To Use**



This program utilizes vectors and matrices with the glm library, which handles the complications of matrix math into specialized data types and functions.



During the render loop, the mouse position of the user is recorded each loop. The mouse position is used to calculate the translations of the flower and bee. Position of the bee is determined by mouse position plus sin(glfwGetTime()) on the x and plus cos(glfwGetTime()) on the y, which is how the bee spins. Additionally, the bee is rotated around the z-axis by sin(glfwGetTime()) to make the bee tilt left and right.




https://github.com/user-attachments/assets/6e43305e-7109-4952-9c61-ff704e3d5890





# **Additional Information**



Key bindings

* esc - closes application.
* mouse movement - moves flower and bee follows.



Open-source files and headers used

* stb\_image.h
* Findglfw3.cmake
* glm

Dependencies

* glfw3.h
* glfw3native.h
* GLFW\lib\lib-vc2026
* khrplatform.h
* glad.h
* glad.c

