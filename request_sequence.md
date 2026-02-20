# PolyWave Request Sequence

For every task, follow this exact sequence:

1. **Code Edits**: Modify only the necessary files for the specific task.
2. **Compile/Build**: Run the build script and report any errors or warnings.
3. **PluginVal Validation**: Test with `pluginval --strict-level 5`. If it fails, fix the code immediately before proceeding.
4. **Audio/Visual Test**: Manually verify (or have the user verify) that clicks are gone and visuals move correctly.
5. **Commit**: Git commit with a descriptive message (e.g., `feat: Phase 11 - Independent Layer Filters`).
6. **Update Docs**: Refresh `PolyWave_Manifesto.md` or `PolyWave_Roadmap.md` to reflect the new state.