# your-files-as-bmp - By AtexBg

## What is it?
As its name suggests, this is a small simple program i made to convert any file (yes, literally **ANY** file) into a BMP image.
As you may already guess, this will not make an image which have sense, but it's still funny to see *your files as BMP* images.

## How does it work?
It simpely opens a new file containing the hardcoded header with the addition of the correct width and height values (which are equal to `sqrt( File size ) / BPP`), and then it add the contents of the file directy without any conversion or changes.

I know i should properly calculate other things, but this is simple and works, and i don't mind not writing *professional & clean* code here

## Usage:
**Compile** by running `make` (works on Windows and Linux) or grab the binaries from the [Releases](https://github.com/AtexBg/your-files-as-bmp/releases) tab or the [bin folder](https://github.com/AtexBg/your-files-as-bmp/tree/main/bin).

Run the program as first argument the file to convert to BMP.
ex: `asbmp.exe file.bin` will create image `file.bin.bmp`

/!\\ Small files will make small images, files over 2GB will make the program crash


### Here is this file's code as an image : 
![main.c.bmp](main.c.bmp)
###### (upscaled x10)



**License** : *GPLv3*

**AtexBg** @ Feb *2026*