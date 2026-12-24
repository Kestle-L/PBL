# third_party

`stb_image.h` 已从课程样例复制到本目录，用于 BMP/PNG/JPG 纹理解码。
`texture.cpp` 中定义了 `STB_IMAGE_IMPLEMENTATION` 并包含它；其他文件只使用
`#include "stb_image.h"` 即可。

```cpp
#include "stb_image.h"
```
