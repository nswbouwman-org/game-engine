<sub>[Home](../README.md) / [C++](./README.md) / Naming </sub>

# C++ Naming Conventions

## File Names

- All files are named after the namespace or main type they contain, in snake_case (e.g. ``actor.h`` for ``actor``)
- All cpp files must have a header file with the same name and path relative to the module directory or public/private folder
    - Only exception: Test files and automation specs
- All tests are contained in a cpp file ending in ``_tests``, e.g. ``actor_tests.cpp``
    - Tests may have a header file to declare types that are only required for the tests in the cpp file, but this should be rarely needed and avoided
- Automation specs are defined in files that use the name of the type that is used as a base and end in ``.spec.cpp``, e.g. ``actor.spec.cpp``
- Folder names are snake_case as well

## Capitalization

- All names of types, fields, variables, functions, namespaces, enumerators, template parameters and concepts use snake_case
- Macros use UPPER_SNAKE_CASE and should be prefixed with the project/library name to avoid collisions, e.g. ``MYLIB_ASSERT``
- Abbreviations are written like any other word in lower case: ``http_request``, ``hdmi_port``, ``usb_device``
- Do not use Hungarian notation or type prefixes (no ``T``, ``U``, ``A``, ``F``, ``E``, ``I``, ``S``, ``C`` prefixes). Use namespaces instead of name prefixes to avoid naming conflicts, e.g.
    ```cpp
    // Scope: Open Utilities
    // + core_library = name of the class within the scope
    namespace ouu { class core_library {}; }
    ```

## Type Suffixes

- Abstract base classes may be suffixed with ``_base``
- Pure interface types (only pure virtual functions) are suffixed with ``_interface``
- Collections of related free/static functions are suffixed with ``_utils`` (see [Utility Functions](CodeOrganization.md#utility-functions))
- Enums are declared as ``enum class`` and named like any other type. Enumerators are snake_case without prefix:
    ```cpp
    enum class match_state
    {
        entering_map,
        in_progress,
        aborted
    };
    ```
- Concepts are named after the capability they require, e.g. ``sortable``, ``has_size``
- Type traits are named ``is_foo`` / ``has_foo``, with ``is_foo_v`` for the variable template and ``foo_t`` for alias templates that evaluate to ``::type``

## Namespaces

We encourage the following namespace pattern:

```cpp
// General pattern
namespace game_or_library::module::detail::foo::bar {}
```

The elements have the following meanings:

- ``game_or_library`` is a project identifier. We recommend using the game project or library name.
- ``module`` should be your code module. This may be omitted for projects that have a single module.
- ``detail`` is optional. It should be added for namespaces that contain implementation details which are not interesting for public API.
    Often times this will contain nested template definitions that are not meant to be used directly.
    (``private`` cannot be used here because it is a keyword.)
- ``foo::bar`` are optional nested namespaces. Use any names that make sense to you. We recommend only going two levels deep from this point.

### Examples

```cpp
// Tuple implementation details of the core module
namespace acme::core::detail::tuple {}

// Online services module
namespace acme::online {}

// Implementation details of acme::online namespace members
namespace acme::online::detail {}

// Array utility functions from the runtime module of the 'open_utilities' library
namespace ouu::runtime::array_utils {}

// Game project namespace for 'puzzle_platformer' game
namespace puzzle_platformer {}
```

## Template Parameters

- Type template parameters are suffixed with ``_type``. Unless you have a single unambiguous type, in which case you can use the single letter ``T``.
    ```cpp
    // good - the type names state clearly what purpose they serve
    template<typename element_type, typename allocator_type>
    class dynamic_array {};

    // good - it's unambiguous that T is the target type after the cast
    template<typename T>
    T* checked_cast(base* object);

    // bad - what are T and U?
    template<typename T, typename U>
    class dynamic_array {};

    // bad - at the class header it's clear that element is a type template parameter.
    // This information is lost in the template body, so suffixing with '_type' is required.
    template<typename element, typename allocator>
    class dynamic_array {};
    ```
- Non-type template parameters, e.g. integers have no special prefix/suffix notation, so the names are indistinguishable from static member variables, e.g. ``inline_allocator::num_inline_elements``
- Template template parameters are suffixed with ``_template``, e.g.
    ```cpp
    template<typename element_type, template<typename> typename container_template>
    class container_wrapper {};
    ```

## Type Aliases

Type aliases defined via typedefs or using declarations follow the regular type naming conventions with some addendums:

- Nested aliases that make a type usable in generic code follow standard library naming: ``value_type``, ``size_type``, ``iterator``, ``const_iterator``, etc.
- Use the ``_ptr`` suffix for aliases of smart pointer types:
    ```cpp
    // good
    using data_ptr = std::shared_ptr<std::vector<uint8_t>>;
    using asset_tree_item_ptr = std::shared_ptr<asset_tree_item>;

    // bad
    using data = std::shared_ptr<std::vector<uint8_t>>;
    using sp_data = std::shared_ptr<std::vector<uint8_t>>;
    ```
- Use the ``_type`` suffix to shorten template type parameters or alias types dependent on template type parameters:
    ```cpp
    template<typename element_type, int32_t num_elements>
    class sim_buffer
    {
        // good
        using iterator_type = sim_buffer_iterator<contiguous_buffer<element_type, num_elements>, element_type>;

        // bad
        using iter = sim_buffer_iterator<contiguous_buffer<element_type, num_elements>, element_type>;
    };
    ```
- Use the ``_t`` suffix for alias templates that evaluate to the ``::type`` of a trait, ``_v`` for variable templates that evaluate to ``::value``:
    ```cpp
    template<typename T>
    using remove_const_t = typename remove_const<T>::type;
    ```
- Use ``super`` to alias the primary parent class:
    ```cpp
    class foo : public bar, public foo_bar_interface
    {
        // good
        using super = bar;
        // bad - only use super for "primary" super classes
        using super = object;
        // bad - not even for implemented interfaces
        using super = foo_bar_interface;
    };
    ```
- Use ``type`` for type traits that return a type - implemented either as template or struct
    ```cpp
    // good
    template <> struct unsigned_int_type<4> { using type = uint32_t; };

    // bad - type alias outside of a type trait context
    using type = std::shared_ptr<std::vector<uint8_t>>;
    ```

## Variables and Fields

- Variable and field names are composed of nouns.
- Boolean variables and fields must be prefixed by ``is_``, ``has_``, ``should_`` or similar. The rest of the name is supposed to be a noun.
- Non-public data members of classes have a trailing underscore. Public members of plain data structs do not.

```cpp
// good
bool is_pending_destruction;
skin current_skin;

// bad
bool out_there;            // missing prefix
bool pending_destruction;  // missing verb
```

### Shadowing

Shadowed fields/variables are not allowed. MSVC allows variables to be shadowed from an outer scope, but GCC will not allow this, with good reason: It makes references ambiguous to a reader and hides mistakes. The trailing underscore on data members removes the most common source of shadowing (constructor and setter parameters).

For example, there are four variables with the name ``count`` in this member function:

```cpp
int32_t count = 42;

class some_class
{
public:
    void func(const int32_t count)
    {
        for (int32_t count = 0; count != 10; ++count)
        {
            // Use count
        }
    }

private:
    int32_t count = 1000;
};
```

## Functions

- Function names are verbs
- The verb describes the function's effect or return value if the function has no side effects
- Const functions that only return a boolean should be named like a question (mostly ``has_`` or ``is_`` prefix) which matches boolean field naming
- Non-const functions that do not just determine and return a value but also modify an object's state should reflect this (e.g. ``check_...`` instead of ``get_...``, ``has_...`` or ``is_...``)
- Callback/event bound functions begin with ``handle_`` prefix (see [Events and Callbacks](#events-and-callbacks))
- Hooks for derived classes that are invoked in response to an event of the class itself are named ``handle_...`` as well, e.g. ``handle_killed()``

## Function Parameters

Parameters that are passed in or in and out may be prefixed with ``in_`` or ``in_out_`` respectively. Out parameters must be prefixed with ``out_``.

```cpp
bool trace(hit_result& out_hit_result);
```

## Events and Callbacks

_The following rules apply to all kinds of callback mechanisms (single cast delegates, multicast delegates, signals, events)._

- Event/callback fields are always prefixed with ``on_``, e.g.
    ```cpp
    component_overlap_event on_component_overlapped;
    ```
- Event types may follow one of two naming styles:
    - Reusable event/delegate types:
        ```cpp
        // general rule: name + _event/_delegate, e.g.
        component_overlap_event
        component_overlap_delegate
        ```
    - Events that are required for a single instance may be called exactly like the instance with a ``_delegate`` suffix:
        ```cpp
        on_component_overlapped_delegate on_component_overlapped;
        ```
- Events that share the same signature may be declared with a shared type ending with ``_delegate``:
    ```cpp
    load_delegate;        // used for all kinds of loading events
    gui_request_delegate; // used for various GUI request events
    // etc
    ```
    When in doubt, you should still create individual event types, esp. because it makes changing signatures easier.
- Try to make it obvious from the event instance names at which time an event will be invoked, e.g.
    ```cpp
    // good - it's clear when the individual events are called
    // this would still be true if only a single one of these events would exist
    load_delegate on_load_request_submitted;
    load_delegate on_load_started;
    load_delegate on_load_progress;
    load_delegate on_load_completed;

    // bad - it's hard to tell when exactly this is called
    load_delegate on_load;
    ```
- Functions that are bound to events should be named like the event instance with ``handle_`` prefix instead of ``on_``:
    ```cpp
    void handle_explosion();      // good: clear
    void on_explosion();          // bad: on_explosion is the name of the event itself, but should not be used for functions bound to it
    void deal_explosion_damage(); // bad: This may be called in handle_explosion, but it's usually cleaner to have a separate function for event binding
    ```
- Events with parameters must document their parameters. If the usage of a parameter changes, a new event type should be created.

    Documentation of parameters should happen at event type level:
    ```cpp
    // good - add inline comment
    using file_loaded_delegate = std::function<void(const std::string& /*file_path*/)>;

    // better - adding function style comment
    /**
     * Delegate that will be called when a file was loaded
     * @param file_path - System file path of the newly loaded file
     */
    using file_loaded_delegate = std::function<void(const std::string& file_path)>;
    ```
    Putting this info at instance level is good too, but should exactly match the type info. The basic expectation what parameters contain which information should be the same for all event instances!

    See this example:
    ```cpp
    //-----------------------
    // BAD CODE. DO NOT USE!
    //-----------------------

    // Delegate used for file system operations.
    using file_operation_delegate = std::function<void(const std::string&)>;

    /**
     * Called when a file was loaded from the file system
     * @param file_path - System file path of the newly loaded file
     */
    file_operation_delegate on_file_loaded;

    /**
     * Called when a file was checked out from source control
     * @param file_path - Source control path relative to workspace root
     */
    file_operation_delegate on_file_checked_out;
    ```
    In the above example the contents of the string parameter changed from one event instance to the other, which may cause some issues if you bind functions to both events.

## Example (Functions, Events, Callbacks)

To demonstrate the result of the conventions above, take the following practical example of commonly needed functions/events in a game character. Please note that the functions are written inline and some boilerplate code is omitted for brevity.

```cpp
class foo_character : public character_base
{
public:
    // Notify external objects about the character being killed
    kill_event on_killed;

    // The only instance where a function may be called on_...
    // is one that exposes an event.
    simple_event& on_damage_received()
    {
        return damage_received_event_;
    }

    // Alternative: Expose the event via function that takes in a callback.
    // This has the advantage of not exposing internal state.
    void on_damage_received(const simple_callback& in_callback)
    {
        damage_received_event_.add(in_callback);
    }

protected:
    // Called handle_...
    // -> we immediately know this is caused from an external event
    // most likely on a different object
    void handle_component_hit(float velocity)
    {
        // calculate damage from hit
        // [...]
        deal_damage(damage);
    }

    void deal_damage(float damage)
    {
        float health_before = health_;
        health_ -= damage;
        damage_received_event_.broadcast();
        if (health_ <= 0 && health_before > 0)
        {
            kill(damage);
        }
    }

    // Kills this character
    // Active verb -> not an event handler, not an event
    void kill(float damage)
    {
        // [...]
        handle_killed(damage);
    }

    // Event handler from an own event.
    // Can either be bound to the event object or invoked explicitly (this is the case here).
    // Derived classes may override it to extend the reaction to being killed.
    virtual void handle_killed(float damage)
    {
        trigger_ragdoll(damage);
        play_animation(get_death_animation());
        // [...]
        on_killed.broadcast(damage);
    }

private:
    // Internal event that is exposed via on_damage_received() function above.
    // No strict naming conventions, because it's not part of the API.
    // I would recommend replacing the usual on_ prefix with an _event suffix like so:
    simple_event damage_received_event_;

    float health_ = 100.f;
};
```
