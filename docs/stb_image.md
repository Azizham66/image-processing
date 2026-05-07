# stb_image v2.30

public domain image loader - http://nothings.org/stb

no warranty implied; use at your own risk

## Basic usage

Do this:

```c
#define STB_IMAGE_IMPLEMENTATION
```

before you include this file in *one* C or C++ file to create the implementation.

```c
// i.e. it should look like this:
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
```

You can `#define STBI_ASSERT(x)` before the `#include` to avoid using `assert.h`.
You can also `#define STBI_MALLOC`, `STBI_REALLOC`, and `STBI_FREE` to avoid using `malloc`, `realloc`, and `free`.

## Quick Notes

Primarily of interest to game developers and other people who can avoid problematic images and only need the trivial interface.

Supported formats:

- JPEG baseline & progressive (12 bpc/arithmetic not supported, same as stock IJG lib)
- PNG 1/2/4/8/16-bit-per-channel
- TGA (not sure what subset, if a subset)
- BMP non-1bpp, non-RLE
- PSD (composited view only, no extra channels, 8/16 bit-per-channel)
- GIF (*comp always reports as 4-channel)
- HDR (radiance rgbE format)
- PIC (Softimage PIC)
- PNM (PPM and PGM binary only)

Additional capabilities:

- decode from memory or through FILE (define STBI_NO_STDIO to remove code)
- decode from arbitrary I/O callbacks
- SIMD acceleration on x86/x64 (SSE2) and ARM (NEON)

## Documentation

### Limitations

- no 12-bit-per-channel JPEG
- no JPEGs with arithmetic coding
- GIF always returns *comp=4

### Basic usage

```c
int x,y,n;
unsigned char *data = stbi_load(filename, &x, &y, &n, 0);
// ... process data if not NULL ...
// ... x = width, y = height, n = # 8-bit components per pixel ...
// ... replace '0' with '1'..'4' to force that many components per pixel
// ... but 'n' will always be the number that it would have been if you said 0
stbi_image_free(data);
```

Standard parameters:

- `int *x` -- outputs image width in pixels
- `int *y` -- outputs image height in pixels
- `int *channels_in_file` -- outputs # of image components in image file
- `int desired_channels` -- if non-zero, # of image components requested in result

The return value from an image loader is an `unsigned char *` which points to the pixel data, or `NULL` on an allocation failure or if the image is corrupt or invalid. The pixel data consists of `*y` scanlines of `*x` pixels, with each pixel consisting of N interleaved 8-bit components; the first pixel pointed to is top-left-most in the image. There is no padding between image scanlines or between pixels, regardless of format.

An output image with N components has the following components interleaved in this order in each pixel:

- `N=1` grey
- `N=2` grey, alpha
- `N=3` red, green, blue
- `N=4` red, green, blue, alpha

If image loading fails for any reason, the return value will be `NULL`, and `*x`, `*y`, `*channels_in_file` will be unchanged. The function `stbi_failure_reason()` can be queried for an extremely brief, end-user unfriendly explanation of why the load failed.

Paletted PNG, BMP, GIF, and PIC images are automatically depalettized.

To query the width, height and component count of an image without having to decode the full file, you can use the `stbi_info` family of functions:

```c
int x,y,n,ok;
ok = stbi_info(filename, &x, &y, &n);
// returns ok=1 and sets x, y, n if image is a supported format,
// 0 otherwise.
```

### Config and Extra Features

Please refer to the source comment block for additional details regarding I/O callbacks, SIMD support, HDR, iPhone PNGs, Unicode support, and configuring decoder implementations via macros.
