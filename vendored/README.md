# Vendored Libraries

This directory houses all external library source. If we didn't write it ourselves, it should go here.

## List Of Vendored Libraries

Here is a list of the current libraries we are vendoring. You can find more details for each below in its respective section:

- [log.c](#logc)
- [Simple DirectMedia Layer (SDL)](#simple-directmedia-layer-sdl)
- [SDL - TrueType Font](#sdl---truetype-font)
- [SM83 Single Step Tests](#sm83-single-step-tests)
- [cJSON](#cjson)

## Libraries

### Log.c

**Directory:** log.c-master <br>**Author:** [rxi](https://github.com/rxi) <br>**Version:** Unavaliable (No version history) <br>**Date Pulled:** 2026/01/07 <br>**License:** [MIT license](https://github.com/rxi/log.c/blob/master/LICENSE) <br>**Git Repo:** https://github.com/rxi/log.c 

Log.c is a simple and lightweight logging library written in C99.

Note that some changes to the source have been made. In particular:

- Truncated the file trace to be relative to the projects root directory. This is to make reading the logs a bit easier while removing most of the bloat.
- Added modularization to the logs allowing each file to define it's own logging level and name. Multiple files can claim to be the same module by setting the same logging name.
- Changed the logging format to be `TIME LEVEL [MODULE] FILE:LINE` 
- Changed how fatal logging works. Automatically handles program termination now, both gracefully and non-gracefully

### Simple DirectMedia Layer (SDL)

**Directory:** SDL-release-3.4.22 <br>**Author:** [libsdl-org](https://github.com/libsdl-org) <br>**Version:** Release 3.4.22 <br>**Date Pulled:** 2026/12/29 <br>**License:** [zlib license](https://github.com/libsdl-org/SDL/blob/release-3.4.22/LICENSE.txt) <br>**Git Repo:** https://github.com/libsdl-org/SDL/tree/release-3.4.22 <br>

Simple DirectMedia Layer (SDL) is a cross-platform library designed to make it easy to write multi-media software, such as games and emulators.

### SDL - TrueType Font

**Directory:** SDL_ttf-release-3.2.2 <br>**Author:** [libsdl-org](https://github.com/libsdl-org) <br>**Version:** Release 3.2.2 <br>**Date Pulled:** 2026/12/29 <br>**License:** [zlib license](https://github.com/libsdl-org/SDL_ttf/blob/release-3.2.2/LICENSE.txt) <br>**Git Repo:** https://github.com/libsdl-org/SDL_ttf/tree/release-3.2.2 <br>

Extension library for Simple DirectMedia Layer (SDL) that provides rendering capabilities for True Type Fonts (.ttf).

### SM83 Single Step Tests

**Directory:** SingleStepTests_sm83 <br>**Author:** [raddad772](https://github.com/raddad772) <br>**Version:** 1 <br>**Date Pulled:** 2026/12/29 <br>**License:** [MIT license](https://github.com/SingleStepTests/sm83/blob/main/LICENSE) <br>**Git Repo:** https://github.com/SingleStepTests/sm83/tree/main <br>

Repository containing simple individual M-Cycle tests for every opcode on the SM83 processor.

### cJSON

**Directory:** cJSON_1.7.19 <br>**Author:** Open Source Contributors <br>**Version:** 1.7.19 <br>**Date Pulled:** 2026/12/30 <br>**License:** [MIT license](https://github.com/DaveGamble/cJSON/blob/v1.7.19/LICENSE) <br>**Git Repo:** https://github.com/DaveGamble/cJSON/tree/v1.7.19 <br>

Lightweight JSON parsing library.

