#!/bin/bash
# PolyPulse Plugin Validation Script
# Usage: ./run_validation.sh [path_to_vst3]

PLUGINVAL="/usr/local/bin/pluginval"
VST3_PATH="$1"

# 1. Check for pluginval
if [ ! -f "$PLUGINVAL" ]; then
    echo "Error: pluginval not found at $PLUGINVAL"
    echo "Please download it from: https://github.com/Tracktion/pluginval/releases"
    echo "And install it to /usr/local/bin/pluginval"
    exit 1
fi

# 2. Check VST3 Path
if [ -z "$VST3_PATH" ]; then
    # Default CMake build path for JUCE
    VST3_PATH="build/PolyPulse_artefacts/VST3/PolyPulse.vst3"
fi

if [ ! -d "$VST3_PATH" ]; then
    echo "Error: VST3 bundle not found at: $VST3_PATH"
    echo "Ensure the project is built via CMake."
    exit 1
fi

# 3. Run Validation
echo "=========================================="
echo "Running pluginval (Strict Mode)"
echo "Target: $VST3_PATH"
echo "=========================================="

"$PLUGINVAL" --strict --verbose --validate "$VST3_PATH"
