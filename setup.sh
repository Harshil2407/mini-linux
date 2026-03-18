#!/bin/bash

echo "🔧 Setting up Mini Linux OS Shell..."

# Install required packages
echo "📦 Installing dependencies..."
sudo apt update
sudo apt install -y gcc make libreadline-dev

# Compile project
echo "⚙️ Compiling project..."
make

# Rename executable
mv myOS myos

# Move to /usr/local/bin for global access
echo "🚀 Installing globally..."
sudo mv myos /usr/local/bin/

# Give permission
sudo chmod +x /usr/local/bin/myos

echo "✅ Setup Complete!"
echo "👉 You can now run your shell by typing: myos"
