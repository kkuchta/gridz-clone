import js from '@eslint/js';
import globals from 'globals';

export default [
  { ignores: ['node_modules/', '.amp/', 'harness/work/', 'harness/out/', 're/ghidra/', 're/decomp/'] },
  js.configs.recommended,
  {
    languageOptions: { ecmaVersion: 'latest', sourceType: 'module', globals: { ...globals.node } },
    rules: { 'no-unused-vars': ['error', { args: 'none', caughtErrors: 'none' }] },
  },
  { files: ['game/src/**'], languageOptions: { globals: { ...globals.browser } } },
];
