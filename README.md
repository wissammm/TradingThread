# C++ Company Simulation

This project is a C++ simulation of a company with traders and managers, demonstrating advanced C++ concepts including classes, threading, smart pointers, CMake build system, and unit testing.

## Features

- **Classes and Inheritance**: Employee base class with Trader and Manager subclasses.
- **Smart Pointers**: Uses `std::unique_ptr`, `std::shared_ptr`, and `std::weak_ptr` for memory management.
- **Threading**: Parallel processing of financial options using `std::async` and `std::future`.
- **CMake**: Configured with CMake for building the project.
- **Testing**: Includes unit tests and benchmarks to verify functionality and performance.

## Building

```bash
mkdir build
cd build
cmake ..
make
```

## Running

```bash
./main
```

## Testing

```bash
./tests
```

This project showcases proficiency in modern C++ development practices.
