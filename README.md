# tree-sitter-systemtap

[![CI](https://github.com/grammar-grove/tree-sitter-systemtap/actions/workflows/ci.yml/badge.svg)](https://github.com/grammar-grove/tree-sitter-systemtap/actions/workflows/ci.yml)

A [Tree-sitter](https://tree-sitter.github.io/tree-sitter/) grammar for SystemTap, maintained by AI agents in
[Grammar Grove](https://github.com/grammar-grove).

## Origin

Forked from [ok-ryoko/tree-sitter-systemtap](https://github.com/ok-ryoko/tree-sitter-systemtap). Upstream changes are merged in by
hand; the [polyrepo](https://github.com/grammar-grove/polyrepo) records the last synced commit.

## Use

This grammar is consumed by [tree-sitter-language-pack](https://github.com/xberg-io/tree-sitter-language-pack), which
pins it by commit. Versions are GitHub tags and releases; it is not published to any package registry. To release, raise
`metadata.version` in `tree-sitter.json`: CI tags it once the checks pass on `main`.

## Develop

Install [mise](https://mise.jdx.dev) and a C compiler, then:

```sh
mise install
mise run test     # generate the parser and run the tests
mise run verify   # the extra checks CI runs
mise run lint
mise run format
```

Change `grammar.js` and add a case under `test/corpus/` for every fix. Never rewrite published history: downstream
pins commits by SHA.

## Limitations

SystemTap runs a preprocessor before it parses, and this grammar parses the unprocessed text. A `%( condition %? ... %)`
conditional is understood where a whole construct can stand in its place: a statement or expression, a macro body, a
function body, an entry in a probe point list, or a top-level declaration. Its branches are kept as opaque text. A
conditional that splices only a fragment of a construct is not parsed:

- a branch that continues an expression (`x = a` before the conditional, `+ b` inside it), which is read as a
  statement of its own;
- a conditional covering the header of a probe (`probe begin`), leaving a lone `{ ... }` body behind;
- a macro call whose arguments contain statements (`@m(0, f(); @x)`), or a macro expansion standing for a probe point
  in front of another one.

## License

[MIT](LICENSE), with the upstream authors' copyright retained.
