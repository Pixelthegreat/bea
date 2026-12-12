# Module `std::map`

## Table of Contents
- [Classes](#classes)
  - [`std::map::Map`](#stdmapmap)
    - [`init` \(0\)](#stdmapmapinit-0)
  - [`std::map::MapIterator`](#stdmapmapiterator)
    - [`init` \(0\)](#stdmapmapiteratorinit-0)

## Classes

### `std::map::Map`
```bea
class std::map::Map<T>
```
_Implements:_
- `std::operator::Index<std::hash::Hashable, T>`
- `std::operator::Index<std::string::String, T>`
- `std::iterator::Iterable<std::pair::Pair<std::hash::Hashable, T>>`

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

### `std::map::MapIterator`
```bea
class std::map::MapIterator<T>
```
_Implements:_
- `std::iterator::Iterator<std::pair::Pair<std::hash::Hashable, T>>`

Brief: Hash map iterator

---

#### `std::map::MapIterator::init` \(0\)
```bea
func init(map: std::map::Map<T>) -> std::none::None
```
Brief: Initialize map iterator

_Parameters:_

_Returns:_
- `std::none::None`

---

