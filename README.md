# MP3 Tag Reader

MP3 Tag Reader is a C-based application that reads and displays metadata from MP3 files using ID3 tags.  
It extracts information such as title, artist, album, year, and genre by parsing the MP3 file format.

---

## Features
- Reads ID3v2 tags from MP3 files
- Displays song title
- Displays artist name
- Displays album name
- Displays year
- Displays genre
- Uses low-level file handling in C

---

## Technologies Used
- C Programming
- File Handling
- ID3 Tag Parsing
- GCC Compiler

---

## Project Structure
```
MP3-Tag-Reader/
│
├── main.c
├── mp3_tag.c
├── mp3_tag.h
├── sample.mp3
└── README.md
```

---

## How to Compile and Run

### Compile
```bash
gcc main.c mp3_tag.c -o mp3_tag_reader
```

### Run
```bash
./mp3_tag_reader sample.mp3
```

---

## Sample Output
```
Title  : Shape of You
Artist : Ed Sheeran
Album  : Divide
Year   : 2017
Genre  : Pop
```

---

## Learning Outcomes
- Understanding MP3 file structure
- Working with binary files in C
- Parsing ID3 metadata
- Improving file handling skills

---

## Author
Bhavya
