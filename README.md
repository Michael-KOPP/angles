# mkp::trigo – Strongly-Typed Circular Angles for C++

`mkp::trigo` is a modern C++ library for **strongly-typed angle manipulation** in both degrees and radians, with full support for circular arithmetic and range checking. It is designed to prevent common errors when working with angles and trigonometry.

---

## Features

* **Strongly-typed angles** (`degrees<T>` and `radians<T>`), preventing accidental mixing of units.
* **Safe conversions** between degrees and radians.
* **Arithmetic operations** directly on angle types.
* **Circular computations**: distance, signed distance, midpoint, and positive modulo.
* **Trigonometric functions** fully compatible with typed angles.
* **Circular range expressions** for checking if an angle lies within a circular interval.
* **Integration with `std::format` and `ostream`**.
* **User-defined literals** for convenient angle creation.

---

## Table of Contents

1. [Basic Usage](#basic-usage)
2. [Angle Types](#angle-types)
3. [Conversions](#conversions)
4. [Trigonometric Functions](#trigonometric-functions)
5. [Circular Operations](#circular-operations)
6. [Circular Range Testing](#circular-range-testing)
7. [Formatting and I/O](#formatting-and-io)
8. [User-Defined Literals](#user-defined-literals)

---

## Basic Usage

Angles are represented using `angle_unit<T, Tag>` for **type safety**, where `T` is a floating-point type and `Tag` distinguishes degrees from radians.

```cpp
mkp::trigo::degrees_f angle_deg(90.0f);
mkp::trigo::radians_d angle_rad(3.14159);
```

---

## Angle Types

* `mkp::trigo::degrees<T>`
* `mkp::trigo::radians<T>`

Type aliases:

```cpp
using degrees_f = degrees<float>;
using degrees_d = degrees<double>;
using radians_f = radians<float>;
using radians_d = radians<double>;
```

---

## Conversions

Angles can be safely converted between units:

```cpp
auto rad = mkp::trigo::angle_cast<radians_d>(angle_deg);
auto deg = mkp::trigo::angle_cast<degrees_d>(angle_rad);
```

All conversions are **compile-time safe**.

---

## Trigonometric Functions

All trig functions accept strongly-typed angles:

```cpp
float s = mkp::trigo::sin(angle_deg);
double c = mkp::trigo::cos(angle_rad);
double t = mkp::trigo::tan(angle_rad);
```

Inverse functions return radians:

```cpp
auto a = mkp::trigo::asin(0.5);
auto b = mkp::trigo::acos(0.5);
auto c = mkp::trigo::atan(1.0);
auto d = mkp::trigo::atan2(1.0, 0.0);
```

---

## Circular Operations

* **`positive_fmod`**: returns the positive remainder modulo the period.
* **`distance`**: minimal circular distance between two angles.
* **`sdistance`**: signed circular distance.
* **`midpoint`**: circular midpoint of two angles.

```cpp
auto a = 350.0_degf;
auto b = 10.0_degf;
auto d = mkp::trigo::distance(a, b); // 20°
```

---

## Circular Range Testing

The `<` and `<=` operators are now **exclusively used to test whether an angle is within a circular interval**, returning `belonging::IN`, `belonging::OUT`, or `belonging::UNDECIDABLE`:

```cpp
using namespace mkp::trigo_literals;

// OUT examples
EXPECT_TRUE(belonging::OUT == (-45._degf <= 90._degf <= 45._degf));
EXPECT_TRUE(belonging::OUT == (-405._degf <= 450._degf <= 45._degf));

// IN examples
EXPECT_TRUE(belonging::IN == (-45._degf <= 0._degf <= 45._degf));
EXPECT_TRUE(belonging::IN == (-405._degf <= 360._degf <= 405._degf));

// UNDECIDABLE examples
EXPECT_TRUE(belonging::UNDECIDABLE == (-45._degf <= 90._degf <= 135._degf));
EXPECT_TRUE(belonging::UNDECIDABLE == (-405._degf <= -450._degf <= 495._degf));
```

These operators **cannot be used for normal arithmetic comparisons**—they are strictly for circular range membership testing.

---

## Formatting and I/O

`mkp::trigo` integrates with `std::format` and `std::ostream`:

```cpp
std::cout << 90.0_degf << "\n";            // prints "90°"
std::format("Angle: {}", 3.14_radd);       // returns "3.14rd"
```

---

## User-Defined Literals

Create angles conveniently using literals:

```cpp
using namespace mkp::trigo_literals;

auto a = 90.0_degf;   // degrees float
auto b = 180.0_degd;  // degrees double
auto c = 3.14159_radd; // radians double
auto d = 1.57_radf;    // radians float
```

---

`mkp::trigo` ensures **safety, clarity, and correctness** for all applications involving circular angles: robotics, games, simulations, physics, or graphics.

Here’s a professional **Build / Installation section** for your README, based directly on your `CMakeLists.txt` setup and using standard CMake conventions:

---

## Build and Installation

`mkp::trigo` is header-only and uses CMake for building and installation. It supports **C++23**.

### Requirements

* **CMake ≥ 3.22**
* **C++23 compiler** (GCC, Clang, MSVC, or equivalent)

### Building

Clone the repository and create a build directory:

```bash
git clone https://github.com/Michael-KOPP/angles.git
cd angles
mkdir build && cd build
cmake ..
cmake --build .
```

This will configure the project and build any tests or examples if included.

### Installing

To install the library to your system or a custom prefix:

```bash
cmake --install . --prefix /path/to/install
```

By default, it installs:

* Headers to `/path/to/install/include`
* CMake package configuration files to `/path/to/install/lib/cmake/angles`

This allows you to use `find_package` in other projects:

```cmake
find_package(mkp::angles 1.0.0 REQUIRED)
target_link_libraries(MyTarget PRIVATE mkp::angles)
```

### Notes

* The library is **header-only**, so no compiled library binaries are needed.
* Tests are available in the `test` subdirectory and can be built with `cmake --build . --target test`.
