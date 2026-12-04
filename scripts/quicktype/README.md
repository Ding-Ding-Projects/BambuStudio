# Quicktype Studio

Choose **Tools > Quicktype Studio** in Bambu Studio, or expand **Quicktype Studio**
on the documentation Tools page. The desktop dialog and the embedded documentation
tool use the same offline workspace.

In **Generate**, paste a JSON sample, choose a target language, then copy or save
the inferred types. Add another source to describe a second example, or use JSON
Schema as input to specify the shape explicitly. GraphQL needs an introspection
schema followed by at least one query. TypeScript source input requires a compiler
host, which the embedded workspace does not provide. TypeScript is available as
an output language. Generation runs in a browser worker. External schema references
cannot be fetched; use a self-contained schema.

In **JSON editor**, choose Tree, Code, Split or Table. Find nodes with a regular
expression or JSONPath, edit their values, inspect history, and send the selection
or whole document to Generate. The language selector supports English, Cantonese
and bilingual labels. Ctrl+Shift+F opens the command palette.

## Rebuilding the bundled workspace

The native resources include the built workspace so installing and opening it
does not require Node.js, a network connection, or an account. The generator,
worker, editor model, controls and styles come from the Apache-2.0 licensed
[quicktype Studio reference](https://github.com/Ding-Ding-Projects/quicktype/tree/7c9fb264047670ad74806dc897b3fe993c25b742/studio).

For a bundle update, use a separate checkout at the pinned revision. Run
`npm ci --ignore-scripts` there and in its `studio` directory, then from its
root run `npm run build --workspace quicktype-core` and
`npm run build --workspace quicktype-graphql-input`. From Bambu Studio run
`node scripts/quicktype/build.mjs <quicktype-checkout>`. This includes an inline
worker for file-based use, plus the distribution notices. Run
`node scripts/quicktype/smoke.cjs <quicktype-checkout>/studio <chromium-executable>`
to exercise changed input, output, editor navigation and the network boundary.
