// B-B07 (docs/MODERN.md, docs/RETAIL_BUGS.md): the launcher reads values
// from autoexec.cfg into small buffers. In retail, strcpy copies a value
// of up to 511 characters into a buffer of 64 or 128 bytes, and an empty
// value makes the code read one character before the buffer.
//
// Included by src/Blood2/Launcher/launcher.cpp (ParseAutoexec) and
// dlgdisplay.cpp (CDisplayModes::ReadDisplayConfig) in BLOOD2SRC_MODERN
// blocks.

#ifndef BB07_CFGVALUE_H
#define BB07_CFGVALUE_H

// Copies the value at pPos (the rest of a line of autoexec.cfg) into
// sDest (nSize bytes), and removes the quotes and line ends at its end.
// As in retail, the first character of the value stays. A value that is
// too long is cut at the end of sDest.
static void BB07CfgValue(char* sDest, int nSize, const char* pPos)
{
	strncpy(sDest, pPos, nSize - 1);
	sDest[nSize - 1] = '\0';

	int nLen = strlen(sDest);
	while (nLen > 1 && (sDest[nLen - 1] == '"' || sDest[nLen - 1] == '\n'))
	{
		nLen--;
	}
	sDest[nLen] = '\0';
}

#endif
