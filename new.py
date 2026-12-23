import sys
import shutil
import os
import subprocess

if len(sys.argv) < 2:
    print("Usage: py new.py <problem_name>   (e.g., a  or  x/a)")
    exit()

path_arg = sys.argv[1].replace("\\", "/")

# Split into folder and filename
if "/" in path_arg:
    folder, filename = os.path.split(path_arg)
    os.makedirs(folder, exist_ok=True)
else:
    # No slash: default folder = "dot"
    folder = "dot"
    filename = path_arg

# Ensure filename ends with .cpp
if not filename.endswith(".cpp"):
    filename += ".cpp"

# Create full path
target_dir = folder
os.makedirs(target_dir, exist_ok=True)
cpp_path = os.path.join(target_dir, filename)

if os.path.exists(cpp_path):
    print(f"File already exists: {cpp_path}")
    exit()

# lc/... uses lc_template.cpp, everything else uses template.cpp (both in the current directory)
top_folder = os.path.normpath(folder).replace("\\", "/").split("/")[0].lower()
template = "lc_template.cpp" if top_folder == "lc" else "template.cpp"

if not os.path.exists(template):
    print(f"Error: {template} not found in current directory.")
    exit()

shutil.copy(template, cpp_path)

# (Optional) Keep the original behavior of creating a tests folder in current directory
os.makedirs("tests", exist_ok=True)

print(f"Created: {cpp_path}")

# Open the file in VSCode (never crash if it can't be opened)
code = shutil.which("code")
if code:
    try:
        subprocess.run([code, cpp_path])
    except OSError as e:
        print(f"Could not open VS Code: {e}")
else:
    print("'code' not found on PATH; open the file manually.")
