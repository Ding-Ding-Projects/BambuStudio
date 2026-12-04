import { resolve, dirname, join } from "node:path";
import { fileURLToPath, pathToFileURL } from "node:url";
import { execFileSync } from "node:child_process";
import { readFileSync, writeFileSync, existsSync, readdirSync } from "node:fs";

const here = dirname(fileURLToPath(import.meta.url));
const reference = resolve(process.argv[2]);
const studio = join(reference, "studio");
const revision = "7c9fb264047670ad74806dc897b3fe993c25b742";
if (execFileSync("git", ["-C", reference, "rev-parse", "HEAD"], { encoding: "utf8" }).trim() !== revision)
    throw new Error("The Studio source does not match the pinned revision.");
const { build } = await import(pathToFileURL(join(studio, "node_modules/vite/dist/node/index.js")));
// Worker bundles have an independent module graph. Retain their redistribution notices too.
const notices = new Map();
function collectNotices() {
    return {
        name: "worker-notices",
        generateBundle() {
            for (const id of this.getModuleIds()) {
                if (!id || id.includes("\0")) continue;
                let directory = dirname(id);
                while (directory !== dirname(directory)) {
                    const manifest = join(directory, "package.json");
                    if (existsSync(manifest)) {
                        const pkg = JSON.parse(readFileSync(manifest, "utf8"));
                        if (pkg.name && pkg.version) {
                            const identity = pkg.name + "@" + pkg.version;
                            if (!notices.has(identity)) {
                                const files = readdirSync(directory).filter(name => /^(licen[cs]e|copying|notice)(\.|$)/i.test(name));
                                notices.set(identity, files.length ? files.map(name => readFileSync(join(directory, name), "utf8")).join("\n") : String(pkg.license || ""));
                            }
                            break;
                        }
                    }
                    directory = dirname(directory);
                }
            }
        }
    };
}
const entry = join(studio, "src/bambu-workspace.ts").replaceAll("\\", "/");
await build({
    root: studio,
    configFile: false,
    resolve: { alias: [{ find: /^quicktype-core$/, replacement: join(reference, "packages/quicktype-core/dist/esm/index.js") }] },
    publicDir: false,
    plugins: [{
        name: "local-studio", enforce: "pre",
        resolveId(id) { if (id.replaceAll("\\", "/").endsWith("/src/bambu-workspace.ts")) return entry; },
        load(id) {
            if (id.endsWith("/src/bambu-workspace.ts") || id.endsWith("\\src\\bambu-workspace.ts"))
                return readFileSync(join(here, "workspace.ts"), "utf8");
        },
        transform(code, id) {
            if (!id.endsWith("/lib/engineClient.ts")) return;
            const pattern = /new Worker\(new URL\("\.\.\/worker\.ts", import\.meta\.url\), \{\s*type: "module",\s*\}\)/;
            if (!pattern.test(code)) throw new Error("Studio worker constructor changed");
            return 'import LocalWorker from "../worker.ts?worker&inline";\n' + code.replace(pattern, "new LocalWorker()");
        }
    }],
    define: { "process.env.NODE_DEBUG": "false" },
    worker: { plugins: () => [collectNotices()], format: "iife", rollupOptions: { output: { inlineDynamicImports: true } } },
    build: {
        outDir: resolve(here, "../../resources/web/quicktype/runtime"),
        emptyOutDir: true,
        license: { fileName: "THIRD-PARTY-LICENSES.txt" },
        target: "es2022", commonjsOptions: { include: [/node_modules/, /quicktype-graphql-input[/\\\\]dist/] },
        lib: { entry, name: "BambuQuicktype", formats: ["iife"], fileName: () => "workspace.js", cssFileName: "workspace" }
    }
});
writeFileSync(resolve(here, "../../resources/web/quicktype/runtime/WORKER-LICENSES.txt"),
    [...notices].sort(([a], [b]) => a.localeCompare(b, "en")).map(([pkg, text]) => pkg + "\n" + text).join("\n\n"));
