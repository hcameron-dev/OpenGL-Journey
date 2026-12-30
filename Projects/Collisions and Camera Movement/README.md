# **Camera system**

A camera in opengl can be controlled using local cordinates and to put those coordinates into a lookat matrix after necessary calculations.

$$
\text{LookAt} =
\begin{bmatrix}
R_x & R_y & R_z & -\mathbf{R} \cdot \mathbf{P} \\
U_x & U_y & U_z & -\mathbf{U} \cdot \mathbf{P} \\
D_x & D_y & D_z & -\mathbf{D} \cdot \mathbf{P} \\
0 & 0 & 0 & 1
\end{bmatrix}
$$

This matrix is used to obtain the camera's position in view space by translating it's local coordinates by world position. The lookat matrix must also translate by the negative world position, because the purpose of view space is to shift the world in the opposite direction the camera wants to go. View space doesn't actually move the camera, it shifts all of the world coordinates.

Additionally, when rotating the camera, euler angles are used. Euler angles consist of yaw, pitch and roll, that essentially rotate the camera/object's axes by certain trigonometric functions.



https://github.com/user-attachments/assets/22e94ccc-b322-4b3f-ae06-d48bba58d520



# **Collision system**

Collisions are calculated differently depending on the shapes. In this case the player has a sphere collider and the walls are using AABB (Axis-Aligned Bounding Box) collisions. To determine if these two shapes are colliding, involves the following formula:

$$
\|\mathbf{C} - \mathbf{Q}\| \leq r
$$

$$
\begin{cases}
\|\mathbf{C} - \mathbf{Q}\| < r & \text{Overlapping} \\
\|\mathbf{C} - \mathbf{Q}\| = r & \text{Touching} \\
\|\mathbf{C} - \mathbf{Q}\| > r & \text{Not colliding}
\end{cases}
$$

$$
\begin{aligned}
\mathbf{C} &= \text{Center of the sphere} \\
\mathbf{Q} &= \text{Closest point in or on the box to } \mathbf{C} \\
r &= \text{Radius of the sphere}
\end{aligned}
$$

The closest point is obtained by clamping the center of the sphere by the box's min and max values. These min and max values are obtained by subtracting the box's center by it's half-extents, which are it's width, height and length divided by 2.



https://github.com/user-attachments/assets/aea5ad43-bf0f-4dea-8f05-d888f6dad704



# **Additional Information**



Key bindings

* esc - closes application.
* mouse movement - camera movement.
* WASD - player movement.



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

