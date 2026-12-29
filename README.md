```
 ╔╦╗┌─┐┌┬┐┌─┐┬─┐┬ ┬  ╔═╗┌─┐┌┐┌┌┬┐┬┌┐┌┌─┐┬
 ║║║├┤ ││││ │├┬┘└┬┘  ╚═╗├┤ │││ │ ││││├┤ │
 ╩ ╩└─┘┴ ┴└─┘┴└─ ┴   ╚═╝└─┘┘└┘ ┴ ┴┘└┘└─┘┴─┘                            
```

### A utility to detect memory allocation and de-allocation in a given scope. Meant to be used for testing environments, not production deployments.


![](https://img.shields.io/github/license/Sidelobe/Hyperbuffer)
![](https://img.shields.io/badge/C++14-blue.svg?style=flat&logo=c%2B%2B)
![](https://img.shields.io/badge/dependencies-STL_only-blue)

The `MemorySentinel` hijacks the all the system's variants of `new` & `delete` as well `malloc` & `free`. When unarmed, it quietly monitors the memory allocation landscape without intervening (quiet infiltration). When armed, and as soon as a "transgression" is detected, the `MemorySentinel` will become active, and either:

* Throw a ` std::bad_alloc` (only for allocation funtions)
* Log to console (while still allocating normally)
* Register the event silently (status can be queried)

#### `MemorySentinel` is very useful in Unit Tests to:

* Monitor dynamic memory allocation during certain function calls / operations
* Simulate out-of-memory conditions (e.g. branch coverage metrics)

#### Allocation Quota
The sentinel's strict zero-allocation-tolerance can be softened by calling `setAllocationQuota(int numBytes)`. If this scenario the sentinel will log allocation until the quota is reached and then behave as usual.

#### Deallocation Monitoring
Deallocations are treated as transgressions by default. Call `setAllowDeallocations(true)` to permit deallocations while armed without permitting allocations.

### Usage

```cpp
MemorySentinel& sentinel = MemorySentinel::getInstance();
sentinel.setTransgressionBehaviour(MemorySentinel::TransgressionBehaviour::THROW_EXCEPTION);
MemorySentinel::setArmed(true);

float* heapObject = new float[32]; // will throw an exception

// After use, disarm Sentinel
MemorySentinel::setArmed(false);
sentinel.clearTransgressions();
```

### Scoped usage

```cpp
{
  ScopedMemorySentinel sentinel;	
  float* heapObject = new float[32];  
} 
// will assert upon exiting scope
```


### Requirements / Compatibility
 - C++14, STL
 - Catch2 Test Framework
 - Supports GCC, Clang; macos & linux -- detects the following (de)allocators:
 	- `malloc`, `calloc`, `realloc`, `free`, `memalign` (GLIBC), `alloc_aligned`, `posix_memalign` (where available)
 	- `new`, `new[]`, `delete`,  `delete[]`
 - Supports MSVC on Windows (functionality reduced):
 	- `new`, `new[]`, `delete`,  `delete[]`

When `__cpp_sized_deallocation` is available, the tests also explicitly call the sized `delete` and `delete[]` overloads. With Clang C++14, `-fsized-deallocation` enables these tests and `-fno-sized-deallocation` skips them;

### Status

![](https://img.shields.io/badge/branch-main-blue)
[![Build & Test](https://github.com/Sidelobe/MemorySentinel/actions/workflows/workflow.yml/badge.svg)](https://github.com/Sidelobe/MemorySentinel/actions/workflows/workflow.yml)

[![Quality Gate Status](https://sonarcloud.io/api/project_badges/measure?project=Sidelobe_MemorySentinel&metric=alert_status)](https://sonarcloud.io/summary/new_code?id=Sidelobe_MemorySentinel)
[![Bugs](https://sonarcloud.io/api/project_badges/measure?project=Sidelobe_MemorySentinel&metric=bugs)](https://sonarcloud.io/summary/new_code?id=Sidelobe_MemorySentinel)
[![Code Smells](https://sonarcloud.io/api/project_badges/measure?project=Sidelobe_MemorySentinel&metric=code_smells)](https://sonarcloud.io/summary/new_code?id=Sidelobe_MemorySentinel)
[![Coverage](https://sonarcloud.io/api/project_badges/measure?project=Sidelobe_MemorySentinel&metric=coverage)](https://sonarcloud.io/summary/new_code?id=Sidelobe_MemorySentinel)
[![Duplicated Lines (%)](https://sonarcloud.io/api/project_badges/measure?project=Sidelobe_MemorySentinel&metric=duplicated_lines_density)](https://sonarcloud.io/summary/new_code?id=Sidelobe_MemorySentinel)	



