# TP1

## Task 1

Given a triangle $T = ABC$ with vertex coordinates $A = (a_0, a_1, a_2)$, $B = (b_0, b_1, b_2)$, $C = (c_0, c_1, c_2)$,
compute the mass matrix coefficients:
$$ \int_{T} \varphi_D \varphi_E \qquad \forall (D,E) \in \{A, B, C\}^2 $$
and the stiffness matrix coefficients:
$$ \int_{T} \nabla \varphi_D \cdot \nabla \varphi_E \qquad \forall (D,E) \in \{A, B, C\}^2$$
NOTE : Only a very limited number of them are different, try to make the computation as simple as possible !

> $\varphi$ are affine functions such as:
> $$ \varphi_X(Y) = \delta_{X,Y} $$
> **Mass matrix**: let $A^* = (0,0)$, $B^* = (1,0)$ and $C^* = (0,1)$, then:
> $$ \varphi^*_A(x,y) = 1 - x - y
\qquad \varphi^*_B(x,y) = x
\qquad \varphi^*_B(x,y) = y $$
> Let $\Phi$ the affine transform from $A^*B^*C^*$ to $ABC$ then:
> $$
    \int_{ABC} \varphi_X \varphi_Y = \int_{A^*B^*C^*} \varphi_X^* \varphi_Y^* |\det J_\Phi|
    = \dfrac{|ABC|}{|A^*B^*C^*|} \int_{A^*B^*C^*} \varphi_X^* \varphi_Y^*
> $$
> with
> $$
M^* = \frac{1}{24} \begin{pmatrix}
    2 & 1 & 1 \\
    1 & 2 & 1 \\
    1 & 1 & 2
\end{pmatrix}
\Longrightarrow
M = \frac{|ABC|}{12} \begin{pmatrix}
    2 & 1 & 1 \\
    1 & 2 & 1 \\
    1 & 1 & 2
\end{pmatrix}
> $$ 
> thus
> $$ \boxed{M = \frac{\left\Vert \overrightarrow{AB} \wedge \overrightarrow{BC} \right\Vert}{24} \begin{pmatrix}
    2 & 1 & 1 \\
    1 & 2 & 1 \\
    1 & 1 & 2
\end{pmatrix}} $$
> **Stiffness matrix**: let $A_h$ the orthogonal projection of $A$ on the line $(BC)$, then:
> $$ \nabla \varphi_A = \dfrac{\overrightarrow{A_hA}}{ |A_hA|^2} $$
> with
> $$ \overrightarrow{A_hA} = \overrightarrow{A_hB} + \overrightarrow{BA} = \overrightarrow{BA} - \left( \overrightarrow{BA} \cdot \overrightarrow{BC} \right) \dfrac{\overrightarrow{BC}}{|BC|^2} $$
> then 
> $$ \boxed{ \int_{ABC} \nabla \varphi_A \cdot \nabla \varphi_B = |ABC| \dfrac{\overrightarrow{A_hA} \cdot \overrightarrow{B_hB}}{ |A_hA|^2 |B_hB|^2} } $$


## Task 2

Given an indexed surface mesh $M$, i.e. a data structure consisting mostly of 
  - an array "positions" of vertices, these are all the vertices in the mesh, listed in there "global" numbering (first listed is vertex 0, second is vertex 1, etc)
  - an array "indices" (its size is 3 times the number of triangles the mesh is made of) of integers, these describe the local to global numbering (the first three indices tell us that the first triangle connects the vertices `positions[indices[0]]`, `positions[indices[1]]` and `positions[indices[2]]`
implement the assembly of the sparse mass and stiffness matrix for this mesh. Loop over triangles of the mesh and add the appropriate contribution (based on Task 1) at the appropriate position in the matrix.   


## Task 3

(optional take the solution one if uninterested)

Build the mesh data structure for a mesh approximating a sphere, with a user configurable "accuracy". Two recommended possibilities :
- start by building a cube where each of the six faces are divided into regular grids of n*n squares, and then blow the cube to the sphere by normalizing the vertex positions (if the cube is centered at the origin, simply replace the cube vertices V by V/norm(V)).Note : the total number of vertices should NOT be 6n^2, since vertices at the boundary between faces are shared degrees of freedom !)  
