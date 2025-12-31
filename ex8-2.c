#include <stdio.h>
#include <windows.h>

#define NULL_TERM ('\0')

int main(void)
{
  HANDLE hFile = INVALID_HANDLE_VALUE;
  DWORD bytesRead = 0;
  char buffer[1024] = {0};

  hFile = CreateFileA(
      "C:\\emu8086\\projects\\archi-8\\file.txt", // file name
      GENERIC_READ,                               // access
      0,                                          // share mode
      NULL,                                       // security
      OPEN_EXISTING,                              // creation disposition
      FILE_ATTRIBUTE_NORMAL,                      // flags
      NULL                                        // template file
  );

  if (hFile == INVALID_HANDLE_VALUE)
  {
    printf("Failed to open file. Error %lu\n", GetLastError());
    return 1;
  }

  // Read the file
  if (!ReadFile(hFile, buffer, sizeof(buffer) - 1, &bytesRead, NULL))
  {
    printf("Failed to read file. Error %lu\n", GetLastError());
    CloseHandle(hFile);
    return 1;
  }

  buffer[bytesRead] = NULL_TERM;
  printf("File contents:\n%s\n", buffer);

  // Close the file
  CloseHandle(hFile);
  return 0;
}
