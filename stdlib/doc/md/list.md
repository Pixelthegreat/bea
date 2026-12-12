# Module `std::list`

## Table of Contents
- [Classes](#classes)
  - [`std::list::List`](#stdlistlist)
    - [`init` \(0\)](#stdlistlistinit-0)
    - [`add` \(0\)](#stdlistlistadd-0)
    - [`getLength` \(0\)](#stdlistlistgetlength-0)
  - [`std::list::ListIterator`](#stdlistlistiterator)
    - [`init` \(0\)](#stdlistlistiteratorinit-0)

## Classes

### `std::list::List`
```bea
class std::list::List<T>
```
_Implements:_
- `std::operator::Index<Int, T>`
- `std::iterator::Iterable<T>`

Brief: List object

---

#### `std::list::List::init` \(0\)
```bea
func init() -> std::none::None
```
Brief: Construct list

_Parameters:_

_Returns:_
- `std::none::None`

---

#### `std::list::List::add` \(0\)
```bea
func add(item: T) -> std::none::None
```
Brief: Add item to list

_Parameters:_
- `item: T`: The item to add

_Returns:_
- `None`

---

#### `std::list::List::getLength` \(0\)
```bea
func getLength() -> Int
```
Brief: Get length of list

_Parameters:_

_Returns:_
- `Int`

---

### `std::list::ListIterator`
```bea
class std::list::ListIterator<T>
```
_Implements:_
- `std::iterator::Iterator<T>`

Brief: List item iterator

---

#### `std::list::ListIterator::init` \(0\)
```bea
func init(list: std::list::List<T>) -> std::none::None
```
Brief: Initialize iterator

_Parameters:_
- `The: list`: to iterate

_Returns:_
- `None`

---

