<sub>[Home](../README.md) / [C++](./README.md) / Documentation </sub>

# C++ Documentation Conventions

These conventions focus mostly on source code comments as 90% of your code's documentation will be written in this format.

For API documentation it should also be totally sufficient. Even if you need some external copy of your API documentation, e.g. because you're writing a publicly available library, your primary source for this external copy should stem from your source code (e.g. generated via Doxygen), so they don't easily get out of sync.

In addition to this you should have a separate archive for additional documents and diagrams that supplement the source code based docs.

## General Commenting Rules
- Write self-documenting code wherever possible

    ```cpp
    // Bad:
    t = s + l - b;

    // Good:
    total_leaves = small_leaves + large_leaves - small_and_large_leaves;
    ```

- Comments should aid the reader and add information to the source code
- Comments that merely repeat what is already expressed in code do not serve any purpose and should be omitted

    ```cpp
    // Bad:
    // increment leaves
    ++leaves;

    // Good:
    // We know there is another tea leaf, because we ruled out all other options.
    ++leaves;
    ```

- Comments of public API should explain intent rather than explaining technical implementation
- All code must be commented reasonably including source files
- Do not comment bad code, rewrite it

    ```cpp
    // Bad:
    // total number of leaves is sum of
    // small and large leaves less the
    // number of leaves that are both
    t = s + l - b;

    // Good:
    total_leaves = small_leaves + large_leaves - small_and_large_leaves;
    ```

- Never contradict the code

    ```cpp
    // Bad:
    // never increment leaves!
    ++leaves;

    // Good:
    // We know there is another tea leaf, because we ruled out all other options.
    ++leaves;
    ```

## Comment Style

### API Documentation
Comments that describe API should follow the following style

- Type docs used for classes, structs, enums, namespaces:

    ```cpp
    /**
     * game_mode is a subclass of game_mode_base that behaves like a multiplayer match-based game.
     * It has default behavior for picking spawn points and match state.
     * If you want a simpler base, inherit from game_mode_base instead.
     */
    class game_mode : public game_mode_base
    {
        ...
    };
    ```

- Function docs for global functions and member functions
    - Single line docs

        ```cpp
        /** Returns true if the match state is in_progress or other gameplay state */
        virtual bool is_match_in_progress() const;
        ```

    - Multi-line docs
    - Multi-line docs with parameter descriptions. Parameter descriptions may be omitted (even for individual parameters) if they add no value.

        ```cpp
        /**
         * Called from commit_map_change before unloading previous level.
         * Used for asynchronous level streaming
         * @param previous_map_name - Name of the previous persistent level
         * @param next_map_name - Name of the persistent level being streamed to
         */
        virtual void pre_commit_map_change(const std::string& previous_map_name, const std::string& next_map_name);
        ```

- Member fields should be documented in the same way as functions
- Enum cases follow the same rules, but they may also use single line comments
    - either above the cases

        ```cpp
        /** Possible state of the current match, where a match is all the gameplay that happens on a single map */
        enum class match_state
        {
            // We are entering this map, actors are not yet ticking
            entering_map,
            // Actors are ticking, but the match has not yet started
            waiting_to_start,
            // Normal gameplay. Specific games will have their own state machine inside this state
            in_progress,
            // Match has ended so we aren't accepting new players, but actors are still ticking
            waiting_post_match,
            // We are transitioning out of the map to another location
            leaving_map,
            // Match has failed due to network issues or other problems, cannot continue
            aborted
        };
        ```

    - or behind the values and left aligned:

        ```cpp
        /** Possible state of the current match, where a match is all the gameplay that happens on a single map */
        enum class match_state
        {
            entering_map,       // We are entering this map, actors are not yet ticking
            waiting_to_start,   // Actors are ticking, but the match has not yet started
            in_progress,        // Normal gameplay. Specific games will have their own state machine inside this state
            waiting_post_match, // Match has ended so we aren't accepting new players, but actors are still ticking
            leaving_map,        // We are transitioning out of the map to another location
            aborted             // Match has failed due to network issues or other problems, cannot continue
        };
        ```

### Headings

Subsections, headings, etc. can use blocks of ``// single line comments`` like this:

- Headings:

    ```cpp
    //////////////////////////////////////////////////////////////////////////
    /// Big Heading: always 74 characters wide
    /// can have multiple lines
    //////////////////////////////////////////////////////////////////////////

    //------------------------------------------------------------------------
    // Medium Heading: always 74 characters wide
    // can have multiple lines
    //------------------------------------------------------------------------

    //-----------------------------
    // Small Heading + single line
    //-----------------------------
    ```

- Long separators (e.g. for separating test cases in a single test file)

    ```cpp
    //////////////////////////////////////////////////////////////////////////
    ```
    or
    ```cpp
    //------------------------------------------------------------------------
    ```

- Virtual function override groups:

    ```cpp
    // - parent_class
    virtual void foo() override;
    virtual void bar() override;
    // --
    ```

### Inline comments

Comments that are placed inline in function definitions and source files should usually use blocks of ``// single line comments``:

```cpp
void foo::bar()
{
    // Number of shares must always be 42 because...
    const int32_t num_shares_to_buy = 42;
}
```

## Attributes and Annotations

Use standard attributes where they document intent in a machine-checkable way, e.g. ``[[nodiscard]]`` for return values that must not be ignored and ``[[maybe_unused]]`` for intentionally unused entities. Attributes are placed before the declaration they apply to and do not replace a doc comment.
