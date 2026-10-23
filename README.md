# nvnote - C++ CLI Snippet Manager

A lightweight, non-volatile command-line utility built in C++ to manage, store, and retrieve developer notes, CP templates, and shell commands.

## Features
- **Fast Appending:** Instantly save snippets from the command line using optimized `ios::app` file operations.
- **In-Memory Operations:** Fast searching and deletion utilizing C++ STL vectors.
- **Persistent Storage:** Data is automatically serialized to a local text file.

## Installation
To use `nvnote`, you need a standard C++ compiler (like `g++`) installed on your system.

1. **Clone the repository:**
   ```bash
   git clone https://github.com/porwalshresth/bookmarker.git
   cd bookmarker
   ```
2. **Compile the source code:**
   ```bash
   g++ init.cpp -o nvnote
   ```
3. **Install globally:**
   ```bash
   sudo cp nvnote /usr/local/bin/
   ```
## Usage
Run the program from your terminal using the following commands:

- **Add a snippet:** `nvnote add "Title" "Tag" "Content"`
- **Retrieve a snippet:** `nvnote search "Title"`
- **View all snippets:** `nvnote list`
- **Delete a snippet:** `nvnote delete "Title"`

*Note: This is the v1.0 architecture (single-file database). Future versions are slated to transition to a multi-file, Obsidian-style CLI notepad.*