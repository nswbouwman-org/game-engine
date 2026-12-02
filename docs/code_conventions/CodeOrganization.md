<sub>[Home](../README.md) / [C++](./README.md) / Code Organization </sub>

# C++ Code Organization

Base rules for all code organization:
- Files, classes, etc. should be organized with the reader in mind rather than the writer.
- Access should be restricted on a minimal API and expose as little of the implementation as possible.

## File Organization

- Prefer creating new files for each type over bundling multiple types together.
- Prefer to create header files over declaring types in cpp files. Especially if the declaration is longer than 5-10 lines
    - One exception: Utility types used for tests (e.g. mocks) may be created at the beginning of the test file.
- Use public/private folders for library source code to separate public header files from private source files
- Consider grouping POD type declarations and interface declarations in separate folders
- Public and private folders should have mirrored subfolders and filenames wherever applicable so related header and source files can be found at matching relative paths, e.g.
    - Header: ``public/components/inventory_component.h``<br>Source: ``private/components/inventory_component.cpp``
    - Header: ``my_game_module/traffic/vehicle_movement.h``<br>Source: ``my_game_module/traffic/vehicle_movement.cpp``
- Use similar names as the standard library for folders if you write code that could also be part of a general purpose library, e.g.
    - Type traits -> traits/
    - Containers -> containers/
    - Math types and utilities -> math/

## Header File Organization

- All declarations belong in header files
- If a type is restricted to internal/private, use a header file in the private folder instead of declaring it directly in the source file
    - Exception #1: Macro based declarations of utility types like log categories, etc
    - Exception #2: Super short utility functions (< 15 lines of code)

- Header files follow this structure:
    1. Copyright
    2. ``#pragma once``
    3. Includes
        1. standard library includes
        2. third party includes
        3. custom code includes
    4. Forward declarations
    5. One or more "main type" declarations, each consisting of
        1. Macro based utility type declarations required for main type (log categories, etc)
        2. Main type (e.g. a class, enum, etc)
        3. Dependent type overloads (e.g. ``to_string`` overload, type traits)

## Source File Organization

Source files follow this structure:
1. Includes
    1. associated header file
    2. other headers sorted alphabetically
2. Type declarations (limited as described in [Header File Organization](#header-file-organization))
3. External variable/member definitions
4. Function definitions in the same order as the declarations in the header file

## Class Member Organization

Use the following sorting of members:
1. Access Level
    - Sort declarations by access level: public, protected, private
    - One big continuous block per access specifier
    - Prefer private over protected and protected over public
    - Expanding access later on is a lot easier than restricting access
2. Member Type
    - Constructors
    - Static member functions providing access to the class itself
    - Nested types
    - Member Fields
    - Member Functions
        - All overrides grouped by parent type like this:
            ```cpp
            // - parent_type_name
            virtual void some_function() override;
            virtual void some_other_function() override;
            // --
            ```
        - Group function overloads together
        - Group by domain

## Namespaces

- Use namespaces to group related types and to avoid name prefixes (see [Naming](Naming.md#namespaces))
- Watch out for the usual namespace pitfalls
    - Naming collisions
    - Missing namespace for forward declarations/function definitions
- using namespace rules:
    - Do not put "using" namespace declarations in the global scope, even in a .cpp file (it will cause problems with "unity" build systems.)
    - Never put "using namespace" in a header file
    - It is fine to put using declarations within another namespace or function body

## Utility Functions

- Utility functions to be used for similar things should be grouped together
    - as static class members of a class called ``foo_utils``
    - OR as free functions in a namespace called ``foo_utils``

- Very isolated utility functions, especially template functions that replicate the functionality of standard library functions can go into the global namespace of your library, e.g. ``move_temp<T>()``, ``checked_cast<T>()``, etc.
