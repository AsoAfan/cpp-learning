# Int Lib

when working with `std::uint-8`, and so on, you  must include integer library(`**cstdint**`) along with `iostream`:

> Not doing that gives you error saying `namespace "std" has no member "uint8_t"`

```cpp
#include <iostream>
#include <cstdint>  
```
