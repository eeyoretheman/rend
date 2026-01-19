# rend
A small utility for slicing and stitching together files.

⚠️ Very early stage of development ⚠️

## Example usage:

Command:
```sh
#    File path             Offset from the start of the file
#    |                     |  _ Number of bytes to read
#    |                     | /
#    v                     v v
rend ./example/goodbye.txt 0 7 \
     ./example/hello.txt 5 2 \
     ./example/goodbye.txt 8 5 \
     ./example/hello.txt 6 -1
```

Output on STDOUT:
```sh
Goodbye, Cruel World!
```