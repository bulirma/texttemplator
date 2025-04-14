# Todo list

## Tests

- lexer components
- context (variables)
- AST parsers

## Exception handling

- review lexer for exception situations
- handle exceptions in parser's TODOs

## Misc

- **maybe**: rename "texttemplator" to "texttemplater"
- implement: `not`, `in`
- correct: `#` (length operator) in expression parser
- consume newlines in parser

## Notes

Implement Expr (and children) that would be able to create all data type nodes.
Each node holds vector of Expr nodes that can create Expr node of the same type.
