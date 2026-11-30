// node test build: pass YGO_* settings through to getenv()
Module.preRun = [].concat(Module.preRun || [], () => { for (const k of Object.keys(process.env)) if (k.startsWith('YGO_')) ENV[k] = process.env[k]; });
