# Numerical Methods

Numerical methods written from scratch in C++20, with the results drawn in real time. The current program simulates a simple pendulum: the motion is integrated on the CPU, the pendulum is drawn by a fragment shader, and its angle and position are plotted live.

![Pendulum demo](docs/demo.gif)

Full quality video: [docs/demo.mp4](docs/demo.mp4)

## How it works

The pendulum has length L = 0.6 m, g = 9.77 m/s^2 and no damping:

```
theta'' = -(g / L) * sin(theta)
```

- **Integration.** The angle is updated first, and the new angle is then used to update the angular velocity. This is the semi-implicit (symplectic) Euler method. It keeps the amplitude bounded, while the fully explicit version gains energy over time.
- **Fixed time step.** The physics runs at 240 steps per second using an accumulator, so it does not depend on the frame rate.
- **Drawing.** `Shaders/pendulum.frag` receives the angle as a uniform and draws the rod and the bob with distance functions over a full-screen quad.
- **Plots.** Dear ImGui and ImPlot show theta, x and y. The `History` slider changes the time window.

## Code that is not called from main

`src/main.cpp` also contains these functions, which are kept as experiments:

| Function | Purpose |
|---|---|
| `forward_euler` | Solves a second-order initial value problem defined in `func` |
| `discretize_func` | Samples a function on a uniform grid |
| `FTCS` | Forward-time, centered-space scheme for the 1D heat equation |

## Examples

Small independent programs in `examples/`:

| Folder | Content |
|---|---|
| `euler_second_order` | Solves `y'' = 5 + 3y - 2y'` with the Euler method and plots it with [Matplot++](https://github.com/alandefreitas/matplotplusplus). It was the start of this repository and has its own CMake file |
| `float_bits` | Prints the sign, exponent and mantissa bits of a `float` (IEEE 754). It is a single file |

## Build

Requirements: Windows, Visual Studio 2022 and CMake 3.21 or later. CMake downloads GLFW, Dear ImGui, ImPlot and ImPlot3D.

Two dependencies are not in the repository and must be placed in `external/` first:

- `external/eigen`: a copy of [Eigen](https://gitlab.com/libeigen/eigen)
- `external/glad`: the output of the [glad 2 generator](https://glad.sh) for OpenGL 3.3 core, without the header-only option

```
cmake -S . -B build
cmake --build build --config Release
cd build/Release
./NumericalMethods.exe
```

Run it from the folder of the executable, because the shaders are loaded with a relative path.

## Known issues

- Pressing `R` should reload the shaders, but it does not work as intended. The program reads the copy in the build folder, so changes to the original files are not picked up until the next build.
- `FTCS` divides by `dx` where the heat equation needs `dx^2`, so its results are not correct yet.
- ImPlot and ImPlot3D follow their development branches, so a future change in them could break the build.

## Pending

- [ ] Fix `FTCS` and plot its solution
- [ ] Add Runge-Kutta 4 and compare its error with Euler
- [ ] Choose the method and the initial conditions from the interface
- [ ] Move each method to its own file
- [ ] Add damping and energy plots
- [ ] Fix the shader reload
