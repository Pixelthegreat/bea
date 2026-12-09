# Module `std::map`

## Table of Contents
- [Classes](#classes)
  - [`std::map::Map`](#stdmapmap)
    - [`init` \(0\)](#stdmapmapinit-0)

## Classes

### `std::map::Map`
```bea
class std::map::Map<T>
```
_Implements:_
- `std::operator::Index<std::hash::Hashable, T>`
- `std::operator::Index<std::string::String, T>`

Brief: Hash map

Unlike lists and arrays, maps do not tightly pack their entries.

---

#### `std::map::Map::init` \(0\)
```bea
func init() -> std::none::None
```
Brief: Initialize map

_Parameters:_

_Returns:_
- `None`

---

