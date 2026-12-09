# Module `std::runtime`

## Table of Contents
- [Functions](#functions)
  - [`std::runtime::println`](#stdruntimeprintln-0)
  - [`std::runtime::println`](#stdruntimeprintln-1)
  - [`std::runtime::panic`](#stdruntimepanic-0)
  - [`std::runtime::assertOutOfBounds`](#stdruntimeassertoutofbounds-0)

## Functions

### `std::runtime::println` \(0\)
```bea
func std::runtime::println(value: std::string::String) -> std::none::None
```
Brief: Print string value

This function is intended to be used either for standard library testing or bypassing the I/O subsystem in general.

_Parameters:_
- `value: String`: The value to print

_Returns:_
- `None`

---

### `std::runtime::println` \(1\)
```bea
func std::runtime::println(value: Int) -> std::none::None
```
Brief: Print string value

This function is intended to be used either for standard library testing or bypassing the I/O subsystem in general.

_Parameters:_
- `value: Int`: The value to print

_Returns:_
- `None`

---

### `std::runtime::panic` \(0\)
```bea
func std::runtime::panic(message: std::string::String) -> std::none::None
```
Brief: Panic

This function should only be used in the following cases: - Debugging - Out of bounds exceptions - It is the only path out

_Parameters:_
- `message: String`: The panic message to print

_Returns:_
- `None`

---

### `std::runtime::assertOutOfBounds` \(0\)
```bea
func std::runtime::assertOutOfBounds(start: Int, end: Int, value: Int) -> std::none::None
```
Brief: Out of bounds assertion

_Parameters:_
- `start: Int`: The start of the range
- `end: Int`: The end of the range
- `value: Int`: The value to compare

_Returns:_
- `None`

---

