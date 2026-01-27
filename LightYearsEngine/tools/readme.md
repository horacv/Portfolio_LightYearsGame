### Tools Directory

This directory contains Python scripts to automate the downloading and installation of required libraries (FMOD and Lua) for the project.

#### Prerequisites

- **Python 3.x**
- **Requests library**: Install via `pip install requests`
- **7-Zip (Windows only)**: Required for FMOD API extraction. Ensure `7z` is in your PATH or installed at the default location.

#### Linux Dependencies for SFML

SFML requires several system libraries to be installed on Linux. You can install them using:

```bash
sudo apt-get update
sudo apt-get install -y \
  libxrandr-dev \
  libxcursor-dev \
  libxi-dev \
  libudev-dev \
  libfreetype-dev \
  libflac-dev \
  libvorbis-dev \
  libgl1-mesa-dev \
  libegl1-mesa-dev \
  libfreetype-dev \
  libopenal-dev \
  xvfb
```

---

### FMOD Studio API Scripts

#### `setup_fmod_api.py` (Recommended)
Downloads and installs the FMOD Studio API in one step.

```bash
python setup_fmod_api.py <username> <password> <platform> <api_version> [--delete-installer]
```
- **username/password**: Your FMOD account credentials.
- **platform**: `windows`, `linux`, or `mac`.
- **api_version**: e.g., `20312` (representing version 2.03.12).
- **--delete-installer**: (Optional) Deletes the downloaded installer after successful extraction.

**Example:**
```bash
python setup_fmod_api.py user@example.com password123 windows 20312 --delete-installer
```

#### `get_fmod_api.py`
Downloads the FMOD Studio API installer only.
```bash
python get_fmod_api.py <username> <password> <platform> <api_version>
```

#### `install_fmod_api.py`
Extracts and copies FMOD API files from a local installer to the project's `libs/fmod` directory.
```bash
python install_fmod_api.py <installer_file> [--delete-installer]
```

---

### Lua Sources Scripts

#### `setup_lua_sources.py` (Recommended)
Downloads and installs the Lua source files in one step.

```bash
python setup_lua_sources.py <lua_version> [--delete-installer]
```
- **lua_version**: e.g., `5.4.8`.
- **--delete-installer**: (Optional) Deletes the downloaded archive after successful extraction.

**Example:**
```bash
python setup_lua_sources.py 5.4.8 --delete-installer
```
