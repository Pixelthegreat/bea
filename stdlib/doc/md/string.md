# Module `std::string`

## Table of Contents
- [Classes](#classes)
  - [`std::string::String`](#stdstringstring)
    - [`init` \(0\)](#stdstringstringinit-0)
    - [`getLength` \(0\)](#stdstringstringgetlength-0)
    - [`bytes` \(0\)](#stdstringstringbytes-0)
  - [`std::string::StringIterator`](#stdstringstringiterator)
    - [`init` \(0\)](#stdstringstringiteratorinit-0)
  - [`std::string::ByteIterator`](#stdstringbyteiterator)
    - [`init` \(0\)](#stdstringbyteiteratorinit-0)

## Classes

### `std::string::String`
```bea
class std::string::String
```
_Implements:_
- `std::operator::Add`
- `std::operator::True`
- `std::operator::Index<Int, U8>`
- `std::iterator::Iterable<U32>`
- `std::hash::Hashable`

Brief: String object

---

#### `std::string::String::init` \(0\)
```bea
func init() -> std::none::None
```
Brief: Construct empty string

_Parameters:_

_Returns:_
- `None`

---

#### `std::string::String::getLength` \(0\)
```bea
func getLength() -> Int
```
Brief: Get length of string

Note that the length returned is the length in bytes, not the length in Unicode characters.

_Parameters:_

_Returns:_
- `Int`

---

#### `std::string::String::bytes` \(0\)
```bea
func bytes() -> std::string::ByteIterator
```
Brief: Get byte iterator

_Parameters:_

_Returns:_
- `Iterator`

---

### `std::string::StringIterator`
```bea
class std::string::StringIterator
```
_Implements:_
- `std::iterator::Iterable<U32>`
- `std::iterator::Iterator<U32>`

Brief: UTF-8 string iterator

---

#### `std::string::StringIterator::init` \(0\)
```bea
func init(string: std::string::String) -> std::none::None
```
Brief: Initialize iterator

_Parameters:_

_Returns:_
- `std::none::None`

---

### `std::string::ByteIterator`
```bea
class std::string::ByteIterator
```
_Implements:_
- `std::iterator::Iterable<U8>`
- `std::iterator::Iterator<U8>`

Brief: Byte string iterator

---

#### `std::string::ByteIterator::init` \(0\)
```bea
func init(string: std::string::String) -> std::none::None
```
Brief: Initialize iterator

_Parameters:_

_Returns:_
- `std::none::None`

---

