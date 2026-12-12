# Module `std::io`

## Table of Contents
- [Classes](#classes)
  - [`std::io::Stream`](#stdiostream)
    - [`write` \(0\)](#stdiostreamwrite-0)
    - [`read` \(0\)](#stdiostreamread-0)
    - [`isAtEnd` \(0\)](#stdiostreamisatend-0)
    - [`write` \(1\)](#stdiostreamwrite-1)
  - [`std::io::FileReader`](#stdiofilereader)
    - [`init` \(0\)](#stdiofilereaderinit-0)
    - [`hasError` \(0\)](#stdiofilereaderhaserror-0)
    - [`getError` \(0\)](#stdiofilereadergeterror-0)
    - [`read` \(0\)](#stdiofilereaderread-0)
    - [`isAtEnd` \(0\)](#stdiofilereaderisatend-0)
    - [`close` \(0\)](#stdiofilereaderclose-0)
  - [`std::io::FileWriter`](#stdiofilewriter)
    - [`init` \(0\)](#stdiofilewriterinit-0)
    - [`hasError` \(0\)](#stdiofilewriterhaserror-0)
    - [`getError` \(0\)](#stdiofilewritergeterror-0)
    - [`write` \(0\)](#stdiofilewriterwrite-0)
    - [`write` \(1\)](#stdiofilewriterwrite-1)
    - [`close` \(0\)](#stdiofilewriterclose-0)
- [Functions](#functions)
  - [`std::io::openReader`](#stdioopenreader-0)
  - [`std::io::openWriter`](#stdioopenwriter-0)
  - [`std::io::println`](#stdioprintln-0)
- [Globals](#globals)
  - [`std::io::stdin`](#stdiostdin)
  - [`std::io::stdout`](#stdiostdout)
  - [`std::io::stderr`](#stdiostderr)

## Classes

### `std::io::Stream`
```bea
abstract class std::io::Stream
```
Brief: Generic input / output stream object

Other interfaces should prefer interacting

---

#### `std::io::Stream::write` \(0\)
```bea
abstract func write(data: std::array::Array<U8>, count: Int) -> Int
```
Brief: Write bytes

This should attempt to write the whole of the array.

_Parameters:_
- `data: Array<U8>`: The bytes to write
- `count: Int`: The number of bytes to write

_Returns:_
- `Int`: The number of bytes written

---

#### `std::io::Stream::read` \(0\)
```bea
abstract func read(data: std::array::Array<U8>, count: Int) -> Int
```
Brief: Read bytes

_Parameters:_
- `data: Array<U8>`: The array to read to
- `count: Int`: The number of bytes to read

_Returns:_
- `Int`: The number of bytes read

---

#### `std::io::Stream::isAtEnd` \(0\)
```bea
abstract func isAtEnd() -> Boolean
```
Brief: Check if stream is at end

_Parameters:_

_Returns:_
- `Boolean`

---

#### `std::io::Stream::write` \(1\)
```bea
func write(data: std::string::String) -> Int
```
Brief: Write string data

_Parameters:_
- `data: String`: The string to write

_Returns:_
- `Int`: The number of bytes written

---

### `std::io::FileReader`
```bea
class std::io::FileReader
```
_Implements:_
- `std::io::Stream`

Brief: File reader object

Please do not instantiate file readers and writers directly. Instead, use the openReader and openWriter functions provided by this module.

---

#### `std::io::FileReader::init` \(0\)
```bea
func init(path: std::string::String) -> std::none::None
```
Brief: Initialize file reader

_Parameters:_

_Returns:_
- `std::none::None`

---

#### `std::io::FileReader::hasError` \(0\)
```bea
func hasError() -> Boolean
```
Brief: 

_Parameters:_
- `Check: if`: reader has error

_Returns:_
- `Boolean`

---

#### `std::io::FileReader::getError` \(0\)
```bea
func getError() -> std::result::Error
```
Brief: 

_Parameters:_
- `Get: error@returns`: Error

_Returns:_
- `std::none::None`

---

#### `std::io::FileReader::read` \(0\)
```bea
func read(data: std::array::Array<U8>, count: Int) -> Int
```
Brief: Read bytes

_Parameters:_
- `data: Array<U8>`: The array to read to
- `count: Int`: The number of bytes to read

_Returns:_
- `Int`: The number of bytes read

---

#### `std::io::FileReader::isAtEnd` \(0\)
```bea
func isAtEnd() -> Boolean
```
Brief: Check if reader is at end

_Parameters:_

_Returns:_
- `Boolean`

---

#### `std::io::FileReader::close` \(0\)
```bea
func close() -> std::none::None
```
Brief: Close file reader

_Parameters:_

_Returns:_
- `std::none::None`

---

### `std::io::FileWriter`
```bea
class std::io::FileWriter
```
_Implements:_
- `std::io::Stream`

Brief: File writer object

Please do not instantiate file readers and writers directly. Instead, use the openReader and openWriter functions provided by this module.

---

#### `std::io::FileWriter::init` \(0\)
```bea
func init(path: std::string::String) -> std::none::None
```
Brief: Initialize file writer

_Parameters:_

_Returns:_
- `std::none::None`

---

#### `std::io::FileWriter::hasError` \(0\)
```bea
func hasError() -> Boolean
```
Brief: 

_Parameters:_
- `Check: if`: writer has error

_Returns:_
- `std::none::None`

---

#### `std::io::FileWriter::getError` \(0\)
```bea
func getError() -> std::result::Error
```
Brief: 

_Parameters:_

_Returns:_
- `std::none::None`

---

#### `std::io::FileWriter::write` \(0\)
```bea
func write(data: std::array::Array<U8>, count: Int) -> Int
```
Brief: Write bytes

_Parameters:_
- `data: Array<U8>`: The array to write from
- `count: Int`: The number of bytes to write

_Returns:_
- `Int`: The number of bytes written

---

#### `std::io::FileWriter::write` \(1\)
```bea
func write(data: std::string::String) -> Int
```
Brief: Write string data

_Parameters:_
- `data: String`: The string to write

_Returns:_
- `Int`: The number of bytes written

---

#### `std::io::FileWriter::close` \(0\)
```bea
func close() -> std::none::None
```
Brief: Close file writer

_Parameters:_

_Returns:_
- `std::none::None`

---

## Functions

### `std::io::openReader` \(0\)
```bea
func std::io::openReader(path: std::string::String) -> std::result::Result<std::io::FileReader>
```
Brief: Open file reader

_Parameters:_
- `path: String`: The path of the file to open

_Returns:_
- `Result<FileReader>`

---

### `std::io::openWriter` \(0\)
```bea
func std::io::openWriter(path: std::string::String) -> std::result::Result<std::io::FileWriter>
```
Brief: Open file writer

_Parameters:_
- `path: String`: The path of the file to open

_Returns:_
- `Result<FileWriter>`

---

### `std::io::println` \(0\)
```bea
func std::io::println(value: std::string::String) -> std::none::None
```
Brief: Print a string to standard output with a newline

_Parameters:_
- `value: String`: The string to print

_Returns:_
- `None`

---

## Globals

### `std::io::stdin`
```bea
let std::io::stdin: std::io::Stream
```
Brief: The standard input stream

---

### `std::io::stdout`
```bea
let std::io::stdout: std::io::Stream
```
Brief: The standard output stream

---

### `std::io::stderr`
```bea
let std::io::stderr: std::io::Stream
```
Brief: The standard error output stream

---

