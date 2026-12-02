<sub>[Home](../README.md) / [C++](./README.md) / Formatting </sub>

# C++ Code Formatting

## Braces

Never omit braces with two exceptions:
```cpp
// early return:
if (condition)
    return;

// early continue:
if (condition)
    continue;
```

## Line Breaks

Always place braces on new lines:
```cpp
if (condition)
{
    statements;
}
else
{
    statements;
}
```

If you're using multiple inheritance, you should place all super classes after the first one on a new line:

```cpp
class foo_bar_component : public component_base,
    public foo_interface,
    public bar_interface
{
    // ...
};
```

Break very long lines (more than 100-200 characters) wherever it makes sense. Indent the following lines of the same statement.

One of the most common cases for this are log lines:

```cpp
LOG_IF(should_log_error, foo_log, error, "An error occurred while reading the coding conventions! (Source actor: {}) "
    "This can happen if you are reading too fast (current reading speed: {})",
    source_actor->get_name(), source_actor->reading_speed);
```

## Indentation

- Indent using tabs (4 characters)
- Align text following non-tab characters (e.g. function parameters, comments) using spaces:
    ```cpp
    // Optionally align function parameters to aid legibility
    my_function(first_param,         second_param, true,  "some string");
    my_function(first_param_variant, second_param, false, "some different string");
    ```
- Indent code by execution blocks
- Indent 2nd/3rd/.. line of statements with line-breaks, e.g.
    ```cpp
    LOG_IF(log_temp, log, "My log message with many parameters {}, {}, {}",
        string_parameter_1, // next lines of statement indented by a single tab
        int_parameter, string_parameter_2);
    // continue without indent after statement
    ```
- Use the same indentation rules for C# and Python files inside the same project

## Spaces within Statements

- Add a space between if/for and parentheses
    ```cpp
    if (my_condition) // good
    if(my_condition)  // bad
    ```
- Don't add a space between function name and parentheses
    ```cpp
    my_function();  // good
    my_function (); // bad
    ```
- Spaces in type declarations:
    - Don't add spaces between type name and `*` or `&`
    - Do add a space before and after const
    - Do add a space between type and variable name
    - Examples:
        ```cpp
        // good
        foo* my_foo;
        const foo* my_foo;
        foo* const my_foo;
        foo const * const my_foo;

        // bad
        foo * my_foo;
        foo*my_foo;
        foo*const my_foo;
        foo const*const my_foo;
        ```

## Switch Statements

- each case must end with one of the following:
    - ``return;``
    - ``break;``
    - ``// falls through`` (or ``[[fallthrough]];``)
- cases with multiple lines must be surrounded by braces
- always include a ``default`` case

## Empty lines

- Leave at most two empty lines between declarations
- Always add an empty line at the bottom of a file to avoid parsing errors with some compilers such as gcc
