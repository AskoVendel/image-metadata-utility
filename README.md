## Introduction
Small Linux utility that finds all the image files and their metadata in given directory. Uses Exiv2 library to display metadata 
and also works recursively(meaning it finds images inside the subdirectories of provided path). Currently works only on Linux.

## Additional information

I tried to make the utility similar to how Linux core utilities work(cd, ls and so on). This means that I used getopt to parse the options and arguments. 
I wanted it to keep simple so I decided to not use getopt_long. This means that only options like -m, -h, -c work and not their long versions like --metadata or --help.


## How to use the utility
First make sure that you have the [Exiv2](https://www.exiv2.org/) library installed. If you decide to use CMake to compile the executable then you also need CMake installed.

To use the utility you first need to compile it. You can do it in 2 ways. Once you have downloaded the source code and CMakeLists file you can either:

1. use CMake to build the executable

```bash
# Navigate to the directory of the files and create a new directory called "build"
# Then inside the "build" directory run the command below
cmake ..

# After that run the command below while still being inside the "build" directory and executable should be created 
make
```

2. Compile the source code directly with a compiler of choice. in that case you need to link the exiv2 library to it, as shown in the example below.

```bash
# Example 
g++ ImageMetadataUtility.cpp -o ImageMetadataUtility -lexiv2
```

Once you have the executable(should be located inside the "build" directory if method 1 was used) 
you can simply run it and provide the options(if you want to see metadata for example) 
or simply provide the path to the directory where you want to find the image files.

```bash
# To see usage info
./ImageMetadataUtility -h

# to see the images and their metadata in images folder
./ImageMetadataUtility -m ~/Desktop/images/
```
