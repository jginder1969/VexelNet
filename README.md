# VexelNet
A novel neural paradigm

  Although the term "Vexel" does have a pre-existing invention and meaning, it can be repurposed in a different context.  The original term refers to pixel art designed to resemble vector graphics.  As such, it has loose definition and limited application, as well as a few decades between (as of time of writing).  It was chosen  for this purpose as a triple portmanteau of Pixel, Vector and Vexing.  Pixel, despite the non-graphic use, referring to the atomization of the basic computational units.  Vector, as is commonly used in physics, especialy in the context of complex coordinates  Vexing, because, frankly, visualizing the internal interactions of the network is challenging.

  Although the modern neural network paradigm is well established and developed, it suffers from several major flaws.  This work hopes to address those flaws by a ground up redesign from basic principles.

  The network can be self designing, and self tuning.  The methodology incorporates using simplified transforms in a parallel processing environment, leveraging complex coordinates and tensor math, and brutal reduction in excess computational overhead.  The goal is to have a multiple orchestra of internally resonant phase spaces, interacting by harmonic similarity rather than by direct, indexed connectisons.  The use of matrix mechanics and lookup tables instead of high resolution is strongly empasized.

  Every byte counts.  Every clock tick risks being one too many.

## Standalone Vexel generator

On Unix-like systems with `/dev/urandom`, build with a C11 compiler and run with
a positive decimal Vexel count and an output path.

```sh
cc -std=c11 -O2 -Wall -Wextra -pedantic vexelgen.c -o vexelgen
./vexelgen 1 vexels.bin
```

On Windows, build from a Visual Studio developer command prompt.

```bat
cl /std:c11 /W4 /O2 vexelgen.c bcrypt.lib
vexelgen.exe 1 vexels.bin
```

Each Vexel occupies 64 bytes and contains 16 consecutive little-endian 32-bit
VNUnits. The file has no header or padding. The generator uses the same
initialization as `vnugen`. Each run obtains a fresh operating-system seed and
uses one continuous pseudorandom stream across all Vexels. Individual VNUnit
patterns can repeat. Bits 7 and 24–31 are pseudorandom. Address, functional position, processing state, and activation
placeholders are zero. An existing output file is overwritten.
