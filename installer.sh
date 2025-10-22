#!/bin/bash
# Usage: ./install_myapp.sh /path/to/myApp
# It will link or copy your binary so you can run `myApp` from anywhere.

APP_PATH="$1"
APP_NAME=$(basename "$APP_PATH")
TARGET_DIR="$HOME/.local/bin"

if [ -z "$APP_PATH" ]; then
  echo "Usage: $0 /path/to/myApp"
  exit 1
fi

if [ ! -f "$APP_PATH" ]; then
  echo "Error: File '$APP_PATH' not found!"
  exit 1
fi

# Ensure local bin exists
mkdir -p "$TARGET_DIR"

# Make executable
chmod +x "$APP_PATH"

# Create a symlink in ~/.local/bin/
ln -sf "$(realpath "$APP_PATH")" "$TARGET_DIR/$APP_NAME"

# Add ~/.local/bin to PATH if missing
if ! echo "$PATH" | grep -q "$HOME/.local/bin"; then
  echo 'export PATH="$PATH:$HOME/.local/bin"' >> ~/.bashrc
  echo 'Added ~/.local/bin to PATH in ~/.bashrc'
fi

echo "✅ Installed '$APP_NAME' to $TARGET_DIR"
echo "🔄 Run 'source ~/.bashrc' or open a new terminal to use it."

