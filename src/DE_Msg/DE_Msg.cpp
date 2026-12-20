// blood2src: DE_MSG.DLL has no code of its own. Its .text is the C run time
// only (libcmt.lib: _DllMainCRTStartup, which calls libcmt.lib's own
// DllMain). But its Rich header counts one more object than the run time
// and the resources give: an object without code, that brings libcmt.lib to
// the link as its default library (/MT). This file is that object.

#include <windows.h>
