---
geometry: margin=0.5in
---

# Components

The library consits of many classes which can be divided in 4 components plus utility classes.
Those 4 components are:

1. Memory
2. Lexer
3. AST
4. Parser

## Memory

For understanding memory handling, you might want to first consult the user documentation about type system.

![Memory diagram](UML/Memory.svg)

The actual data are stored in children of the `Variable` class.
Instances of variables are stored in `Memory` and they can be accessed by assigned id.
Associative arrays are internally handled by memory path nodes.
From high level point of view is therefore the whole memory an associative array.
Memory path is a branch of tree structure of memory nodes (`MemoryPathNode`),
which are either underlying references of associative arrays (`MemoryPathAssocNode`)
or the value leaf nodes (`MemoryPathLeaf`).

Variables aren't dynamically typed per se, but rather the variable is tied to variable id which then points
to replacable variable instance.
That takes place when a variable (or rather identifier i.e. name)
is assigned a different type that it currently holds.

Associative arrays are not exactly copied by reference but rather a shallow copy
that holds the same reference to an associative memory path node.
That means that every occurence of a variable identifier that holds an associative array can in reality be a
different variable (having different variable id).
This occurs under the circumstance when a variable is assigned an associative array during runtime.

## Lexer

![Lexer diagram](UML/Lexer.svg)

Tokenization operates in 4 states that are denoted by `Environment` enumeration class:

- control &mdash; for tokenizing the templating language in control block and expression directives
- template comment &mdash; for ~~tokenizing~~ ignoring template comments
- text &mdash; for tokeninzing template text
- end of string &mdash; denotes the final lexer state when the template is tokenized

For first 3 mentioned environments there are reader classes.
The readers for template comments and template text are quite simple.

The control reader is using consumers for tokenizing keywords and operators (`CharConsumer`, `WordConsumer`),
as well as number literals (`NumberConsumer`) and is responsible for tokenizing the whole language.

## AST

Before explaining the parser which builds the AST. It's important to show the design of the AST.

I decided to distuinguish 3 groups of nodes so the diagrams are more comprehensible:

1. control nodes (control the flow of template generation)
2. expressions
3. binary operator expressions

(Note that there is really no other reason &mdash; at least for the last 2 &mdash; to distinguish them other
than smaller diagrams.)

![AST control nodes diagram](UML/AST_controls.svg)

Control nodes control the flow of the template generation.
Container node or rather its body represents a logical block in a template (for example body of for loop).
It can contain nodes of any type.
If and for nodes are speacial types of container node that evaluate its content based the expressions they contain,
or break and continue nodes presence.

![AST expression nodes diagram](UML/AST_expressions.svg)

![AST binary expression nodes diagram](UML/AST_binary_operator_expressions.svg)

Epression nodes serve to generate dynamic contents of a template.
Each expression node implements (or inherits) methods for getting primitive type values
(which may be an invalid operation).

There are 4 nodes that manipulate memory:

- `AssignmentNode`
- `IndexNode`
- `VarNode`
- `RangeNode`

The latter 2 can only read memory.
Index node modifies memory only to initialize its variable (source node) as associative array
(because it defaults to nil when assigned in runtime).

When evaluating the AST the `eval` method is used to generate the output string.
However, except for assignment node which needs to perform memory modifications,
the evaluation of expression node is handled by getting string value (or value convertible to string) as the output.
The current type is determined by the `value_type` method.

## Parser

Parser is perhaps the most complicated component.

![Parser diagram](UML/Parser.svg) 

Expressions are parsed with expression parser, which implements modified shunting-yard algorithm.
The algorithm is implemented in the `parse` method.
Other methods are called to implement parsing of non-aritmetic operators (subscript and length operator).
There are also helper methods for creating an operation and operand nodes.
Many useful functions are in `ParseUtil.(h|cpp)` files.

Then there is the control directive parser which is responsible for parsing the template language.
There are functions for parsing *for* and *if* headers.
Then there are 2 similar functions `parse` and `parse_statements`.
The `parse` method is used to parse the whole control directive (unless the `end` or `else` tokens are present).
The `parse_statements` method is responsible for recursively parsing a logical control directive block
(block of language statements).

In parser the most important method is `parse_container` which parses a logical block consisting of both
text and template control block and expression directives.
In the case of parsing control block directive, there is a mechanism to parsing the direcitve with
control directive parser and based on the result (`ControlDirectiveParserResult`) to:

- recursively parse logical inner container
- properly connect *if-else* statements
- properly ending the logical inner container

For the last responsibility the `ParseContainerResult` struct is used to pass the state to the
parent level of recursion.

## Utility

Classes for keeping position are used in more components, therefore they are not mentioned in any one of them
(Although text position is used only in lexer).

![Position diagram](UML/Position.svg)

There is also simple exception model.
There are 3 types of exceptions,
which can be constructed via there static methods to give information about the error.

![Exception diagram](UML/Exceptions.svg)

![Component interconnection](UML/Interconnection.svg)
