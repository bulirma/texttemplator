---
geometry: margin=0.5in
---

# Language

## Type system

The templating language is dynamically typed.
There are 4 primitive types of values that can be stored via C++ API:

- 64 bit integer (`std::int64_t`)
- 64 bit floating point number (`std::double_t`)
- boolean value (`bool`) &mdash; literals: `true` and `false`
- text string (`std::string`) &mdash; literals are in single quotes `'<string_literal_contents'`

there are also 2 other special types:

- nil value (default value of unset variable)
- associative array - key-value storage, keys are string, values can be any type

When accessing an array, implicit conversion from number types to string takes place
(same goes for expression evaluation). That means that following two lines access the same variable:

```
array[0]
array['0']
```

Primitive types are copied by value, associative array is copied by reference.

## Control statements

*If* statements (with *else* branch), possible *else-if* cascades:

```
{[
if (<expression>) {
    // code
} esle if (<expresssion>) {
    // code
} else
]}
    {# text #}
{[ end ]}
```

```
{[ if (<expression>) ]}
    {# text #}
{[ end ]}
```

```
{[
if (<expression) {
}
]}
```

```
{[ if (<expression>) ]}
    {# text #}
{[ else ]}
    {# text #}
{[ end ]}
```

For loop with mandatory condition expression, expressions are delimited by comma:

```
{[ for (<init_expression>, <condition_expression>, <step_expression>) ]}
    {# text #}
{[ end ]}
```

For loop with break and continue

```
{[
for (,true,) {
    if (a) { continue }
    break
}
}]
```

## Operators

Following table shows which operators are supported for primitive types.

| operator | name | integer | float | bool | string |
| - | - | - | - | - | - |
| = | assignemnt | yes | yes | yes | yes |
| + | sum | yes | yes | no | yes |
| - | difference | yes | yes | no | no |
| * | product | yes | yes | no | yes |
| / | division | yes | yes | no | no |
| // | integer division | yes | yes | no | no |
| % | remainder (modulo) | yes | yes | no | no |
| == | equality | yes | yes | yes | yes |
| != | unequality | yes | yes | yes | yes |
| < | less than | yes | yes | no | yes |
| <= | less or equal than | yes | yes | no | yes |
| > | greater than | yes | yes | no | yes |
| >= | greater or equal than | yes | yes | no | yes |
| not | logical not | no | no | yes | no |
| and | logical and | no | no | yes | no |
| or | logical or | no | no | yes | no |
| ~ | regex match | no | no | no | yes |
| !~ | regex not match | no | no | no | yes |
| # | length | no | no | no | yes |
| [] | subscript | no | no | no | yes |


# API

For creating a text template the `TextTemplate` class is needed.
You may pass a shared pointer of `spd::logger`.
Optionally exception classes are needed if there is an exception thrown by the template, they are recomended.
For changing the directives you might need `TemplateDirectives` struct.

```cpp
TextTemplate text_template;

// all used variables must be initialized before parsing
// (unless they are set in the template before usage)
text_template.set_int("x", 42);

// use the dot syntax for nesting associative arrays
text_template.set_int("items.count", 10);

std::output;

try {

    // 1st is the template and it's mandatory
    // 2st is the template directive struct which can be omitted
    // last is the newline string (the default is the system one
    //                             LF for UNIX-like,
    //                             CRLF for Windows)
    template.parse("{{ x }}");

    // evaluate the template
    output = template.eval();
} catch (const Exception& e) {
    // catch exception
}

// get the data using std::optional (data might not be available)
std::optional<bool> b = text_template.get_bool("b");
```
