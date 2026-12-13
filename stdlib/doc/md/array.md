# Module `std::array`

## Table of Contents
- [Classes](#classes)
  - [`std::array::Array`](#stdarrayarray)
    - [`init` \(0\)](#stdarrayarrayinit-0)
    - [`getSize` \(0\)](#stdarrayarraygetsize-0)
  - [`std::array::View`](#stdarrayview)
    - [`init` \(0\)](#stdarrayviewinit-0)
    - [`init` \(1\)](#stdarrayviewinit-1)

## Classes

### `std::array::Array`
```bea
class std::array::Array<T>
```
_Implements:_
- `std::operator::Index<Int, T>`

Brief: Fixed size array

Like lists, arrays tightly packs the elements in memory.

---

#### `std::array::Array::init` \(0\)
```bea
func init(size: Int) -> std::none::None
```
Brief: Initialize array

_Parameters:_
- `size: Int`: The size of the array

_Returns:_
- `None`

---

#### `std::array::Array::getSize` \(0\)
```bea
static func getSize() -> Int
```
Brief: Get the array size

_Parameters:_

_Returns:_
- `Int`

---

### `std::array::View`
```bea
class std::array::View<T>
```
_Implements:_
- `std::operator::Index<Int, T>`

Brief: Array view / slice

---

#### `std::array::View::init` \(0\)
```bea
func init(container: std::array::Array<T>, start: Int) -> std::none::None
```
Brief: Initialize with start value

_Parameters:_

_Returns:_
- `std::none::None`

---

#### `std::array::View::init` \(1\)
```bea
func init(container: std::array::Array<T>, start: Int, end: Int) -> std::none::None
```
Brief: Initialize with start and end values

_Parameters:_

_Returns:_
- `std::none::None`

---

