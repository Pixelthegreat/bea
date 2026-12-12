# Module `std::pair`

## Table of Contents
- [Classes](#classes)
  - [`std::pair::Pair`](#stdpairpair)
    - [`init` \(0\)](#stdpairpairinit-0)
    - [`getFirst` \(0\)](#stdpairpairgetfirst-0)
    - [`getSecond` \(0\)](#stdpairpairgetsecond-0)

## Classes

### `std::pair::Pair`
```bea
class std::pair::Pair<T, U>
```
Brief: Pair of items

Pairs are intended to be immutable, hence why direct access to the fields is not allowed.

---

#### `std::pair::Pair::init` \(0\)
```bea
func init(first: T, second: U) -> std::none::None
```
Brief: Initialize pair

_Parameters:_
- `first: T`: The first value
- `second: T`: The second value

_Returns:_
- `None`

---

#### `std::pair::Pair::getFirst` \(0\)
```bea
static func getFirst() -> T
```
Brief: Get the first value

_Parameters:_

_Returns:_
- `T`

---

#### `std::pair::Pair::getSecond` \(0\)
```bea
static func getSecond() -> U
```
Brief: Get the second value

_Parameters:_

_Returns:_
- `U`

---

