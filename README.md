# Sketch3D App

A Qt/OpenGL application for drawing 2D shapes and converting them to 3D.

## Features
- Draw squares, rectangles, and circles
- Scale shapes by dragging corners
- View entire canvas in 3D perspective
- Convert individual shapes to 3D solids (Cube, Cuboid, Sphere)

## How to Use

### Drawing Shapes
- Click **Square** → drag on canvas to draw a square
- Click **Rectangle** → drag on canvas to draw a rectangle
- Click **Circle** → drag on canvas to draw a circle
- Draw as many shapes as you want anywhere on screen

### Scaling Shapes
- Click **Scale** button
- Click on any shape to select it (turns blue)
- Drag the corner handles to resize
- Click empty space to deselect

### 3D View
- Click **3D View** to rotate entire canvas around Y axis
- Click **3D View** again to return to 2D

### Convert Shape to 3D
- Click **Scale** and select a shape
- Click **Convert to 3D**:
  - Square → Cube
  - Rectangle → Cuboid
  - Circle → Sphere

## Technologies
- C++
- Qt 6 (OpenGL, Widgets)
- OpenGL
