OpenGL Assignments - Interaction and 3D Transformations
-------------------------------------------------------

This project contains two OpenGL programs:

1. interaction.cpp
   - Demonstrates interaction, multiple windows, menus, and animations.
   - Features:
     * Main window with a rotating square and user-added circles.
     * Subwindow with an ellipse and menu to change background color.
     * Separate window with a triangle (rotating clockwise) and a circle that "breathes".
     * Right-click menus to start/stop animation and change colors.
     * Left mouse clicks in the main window create new circles at random colors.
     * Keyboard keys (r, g, b, y, o, p, w) change object colors in window 2.

2. cube.cpp
   - Demonstrates 3D transformations and geometry in OpenGL.
   - Features:
     * RGB-colored cube centered at the origin with one vertex pointing forward.
     * Keyboard controls for scaling, rotation, and translation in X, Y, Z directions.
     * Menu to select which transformation to modify (SCALE, ROTATE, TRANSLATE).
     * Keys adjust the current transformation with customizable delta step size.
     * Reset key returns cube to its original state.
     * Depth testing ensures correct rendering of cube faces.

-------------------------------------------------------
How to Build
-------------------------------------------------------
Requirements:
- OpenGL development libraries
- FreeGLUT

To build, simply run:
    make

This will produce two executables:
    ./interaction
    ./cube

-------------------------------------------------------
How to Run
-------------------------------------------------------
Run the programs separately:

    ./interaction   -> launches the interaction and animation demo
    ./cube          -> launches the 3D transformation demo
