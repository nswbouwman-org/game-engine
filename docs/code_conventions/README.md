<sub>[Home](../README.md) / C++ </sub>

# C++ Coding Conventions (snake_case)

These conventions use snake_case for all identifiers, in the style of the C++ standard library.

----

## [Code Organization](CodeOrganization.md)
## [Naming](Naming.md)
## [Documentation](Documentation.md)
## [Formatting](Formatting.md)

## Standard Library

Prefer the facilities of the C++ standard library over hand-rolled or third-party equivalents. Typical choices:

| Purpose                 | Use                                    |
|-------------------------|----------------------------------------|
| Casting                 | ``static_cast<T>()``, ``dynamic_cast<T>()`` |
| Moving / forwarding     | ``std::move()``, ``std::forward<T>()`` |
| Ownership               | ``std::unique_ptr<T>``, ``std::shared_ptr<T>``, ``std::weak_ptr<T>`` |
| Dynamic array           | ``std::vector<T>``                     |
| Fixed size array        | ``std::array<T, N>``                   |
| Associative containers  | ``std::map<T, U>``, ``std::unordered_map<T, U>`` |
| Heterogeneous grouping  | ``std::tuple<T...>``                   |
| String views            | ``std::string_view``                   |

Use the type traits and concepts from ``<type_traits>`` and ``<concepts>`` instead of writing your own.

## Preprocessor / Defines / Macros

- Use the preprocessor as little as possible
    - Prefer using ``constexpr`` variables over defines
    - Prefer using functions/templates over macros
- Using macros is permissible in the following cases:
    - Instead of using variadic functions where type safety is required, e.g. log functions
    - Sparse type declarations (e.g. log categories, type trait overloads)
    - To reduce potential of string typos (e.g. enum to string conversions)
- When using preprocessor switches, use ``#if`` instead of ``#ifdef``
- Try restricting macro definition scope to avoid name collisions
    - define in source files if possible
    - ``#undef`` as early as possible
- Macro names are UPPER_SNAKE_CASE and prefixed with the project name (see [Naming](Naming.md#capitalization))

## const correctness

Use ``const`` when possible for
- global variables (prefer ``constexpr``)
- member functions
- pointer or reference function parameters

Do _not_ use const in the following situations:
- passing parameters by value (see [Parameter Passing](#parameter-passing))
- return values:
    ```cpp
    // Bad - returning a const vector
    const std::vector<std::string> get_some_array();

    // Fine - returning a reference to a const vector
    const std::vector<std::string>& get_some_array();

    // Bad - returning a const pointer to a const vector
    const std::vector<std::string>* const get_some_array();

    // Fine - returning a pointer to a const vector
    const std::vector<std::string>* get_some_array();
    ```

## Parameter Passing

Source: [C++ Core Guidelines F.15](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines#f15-prefer-simple-and-conventional-ways-of-passing-information):
- Prefer simple to understand ways of passing parameters
- When using an "unusual and clever" way to pass a parameter, document the reason (e.g. don't add explicit support for move semantics without good reason)

Stick to the following table when possible and document decisions whenever you pick a different approach:

| parameter functionality | Cheap or impossible to copy type (e.g. ``int``, ``std::unique_ptr<T>``) | Cheap to move (e.g. ``std::vector<T>``, ``std::string``) _or_ Moderate cost to move (e.g. ``std::vector<std::map<T, U>>``, ``big_pod``) or Don't know (e.g. unfamiliar type, template) | Expensive to move (e.g. ``std::array<big_pod, 1024>``) |
|-|-|-|-|
| Out | ``X f()`` | ``X f()`` | ``f(X&)`` |
| In/Out | ``f(X&)`` | ``f(X&)`` | ``f(X&)`` |
| In & read only | ``f(X)`` | ``f(const X&)`` | ``f(const X&)`` |
| In & retain copy | ``f(X)`` | ``f(const X&)`` | ``f(const X&)`` |

When you really want to add explicit move semantics support, check if your parameter falls into one of the following cases:

| parameter functionality | Cheap or impossible to copy type (e.g. ``int``, ``std::unique_ptr<T>``) | Cheap to move (e.g. ``std::vector<T>``, ``std::string``) _or_ Moderate cost to move (e.g. ``std::vector<std::map<T, U>>``, ``big_pod``) or Don't know (e.g. unfamiliar type, template) | Expensive to move (e.g. ``std::array<big_pod, 1024>``) |
|-|-|-|-|
| Out | ``X f()`` | ``X f()`` | ``f(X&)`` |
| In/Out | ``f(X&)`` | ``f(X&)`` | ``f(X&)`` |
| In & read only | ``f(X)`` | ``f(const X&)`` | ``f(const X&)`` |
| In & retain copy | ``f(X)`` | ``f(const X&)`` + ``f(X&&) & move`` | ``f(const X&)`` |
| In & move from | ``f(X&&)`` | ``f(X&&)`` | ``f(X&&)`` |

## Constructor Overloads

- Declare parameterless default constructor using ``= default;`` syntax where possible
- Omit a parameterless constructor if it has no sensible meaning for the type
- Mark single-argument constructors ``explicit`` unless implicit conversion is intended

## Modern C++ Features (C++11 and higher)

Check that your target compilers and platforms support the standard you use. The following features are recommended:

- ``static_assert`` use for compile time assertion. Prefer over any runtime checks, especially for templates.
- ``override`` and ``final`` are strongly encouraged for overriding virtual functions
- ``nullptr`` should be used instead of C-style ``NULL`` macro in all cases.
- ``auto`` keyword for variable types, lambda types and template return types
    - Restrict usage to a minimum where the type is either apparent from immediate context (e.g. construction/assignment) or not expressible (e.g. lambdas, some template code)
- use range based for whenever possible
    - check if iterators have range alternative (e.g. ``std::ranges`` views)
- lambdas
    - lambdas should be as short as possible and replaced with named functions if they exceed a certain length
    - avoid stateful lambdas
    - use explicit capture (e.g. ``[&foo]`` instead of automatic capture (``[&]`` and ``[=]``)
    - use trailing return type whenever possible (e.g. ``[]() -> bool {return true;}``) to make compiler output more relevant/precise
- strongly typed enums
    - use enum classes instead of plain enums wherever possible
    - for bit flags, use an enum class with an explicit underlying type and overload the bitwise operators:
        ```cpp
        enum class flags : uint8_t
        {
            alpha = 0b001,
            beta  = 0b010,
            gamma = 0b100
        };

        constexpr flags operator|(flags lhs, flags rhs)
        {
            return static_cast<flags>(static_cast<uint8_t>(lhs) | static_cast<uint8_t>(rhs));
        }
        ```
- Binary literals should be used when you care about binary representation (e.g. when using bitmasks, see above)

## Include Style

To ensure your module's header files can be included by other modules, you should stick to these two rules:

1. Never use relative paths using ``./`` or ``../`` notation
2. Is your module split in public/private folder?
    - Yes: Use paths relative to the module parent directory for module directory, e.g.
        ```cpp
        #include "my_module/sub_folder/header_file.h"
        ```
    - No: Use paths relative to the module directory itself, e.g.
        ```cpp
        #include "sub_folder/header_file.h"
        ```

## Fundamental Type Aliases

Instead of using built-in integer types like ``int`` and ``short``, use the fixed width types from ``<cstdint>`` when the size matters:
- ``uint8_t``, ``uint16_t``, ``uint32_t``, ``uint64_t`` for unsigned integers
- ``int8_t``, ``int16_t``, ``int32_t``, ``int64_t`` for signed integers
- ``std::size_t`` for sizes and indices of standard containers
- ``std::nullptr_t`` for the type of ``nullptr``, the ``nullptr`` literal should still be used

Standard types that may be used:
- ``bool``
- ``char``
- ``float``
- ``double``

## Literals

String and number literals may be used. Prefer ``std::string_view`` or ``const char*`` for constant strings and use user-defined literal suffixes (e.g. ``"foo"sv``) where they make the type explicit. Do not use raw string literals for text that is displayed to users; route user-facing text through your localization system so it can be translated.

## Logging

Never use a default/global log category or logger for anything other than temporary debug code. Always use/create an appropriate named log category or logger for your module/subsystem.
