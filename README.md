# DFS Image Processing Application

## Overview

The **DFS Image Processing Application** is a desktop-based image analysis application developed using **C++ and Qt Framework**. The application uses the **Depth First Search (DFS)** algorithm to detect connected objects in a binary image.

The system performs image preprocessing, object segmentation, connected component analysis, and statistical analysis of detected objects.

The application can:

- Load and display images
- Convert RGB images into grayscale images
- Apply binary thresholding
- Detect connected objects using DFS
- Count the number of objects
- Find the largest object
- Calculate average object size
- Measure processing time
- Display image processing results


---

# Features

## Image Processing

- Image loading using Qt
- RGB to grayscale conversion
- Binary image generation using thresholding
- Pixel-level image processing using QImage


## Object Detection

The application uses DFS-based connected component detection to:

- Identify individual objects
- Count connected components
- Calculate object sizes
- Find the largest object
- Calculate average object size


## Performance Measurement

The system calculates:

- DFS execution time
- Total number of detected objects
- Object size statistics


---

# Technologies Used

| Technology | Purpose |
|------------|---------|
| C++ | Main programming language |
| Qt Framework | GUI development |
| Qt Widgets | User interface |
| QImage | Image processing |
| OpenCV | Image handling support |
| DFS Algorithm | Connected component detection |
| CMake | Build system |


---

# Project Structure

```
DFS_Image_Processing/

│
├── main.cpp
│
├── MainWindow.h
├── MainWindow.cpp
├── MainWindow.ui
│
├── ImageProcessor.h
├── ImageProcessor.cpp
│
├── DFSProcessor.h
├── DFSProcessor.cpp
│
├── images/
│
└── CMakeLists.txt

```

---

# System Workflow

```
              Input Image
                  |
                  |
                  v
             Load Image
                  |
                  |
                  v
              RGB Image
                  |
                  |
                  v
             Grayscale
                  |
                  |
                  v
            Thresholding
                  |
                  |
                  v
            Binary Image
                  |
                  |
                  v
       DFS Connected Component Analysis
                  |
        -----------------------------
        |            |              |
        v            v              v

 Object Count   Largest Object   Average Size

                  |
                  |
                  v

          Processing Time

```

---

# DFS Algorithm

The application uses DFS to detect connected white regions in a binary image.

## Algorithm Steps

1. Scan every pixel in the binary image.
2. Check whether the pixel is white.
3. Check whether the pixel was already visited.
4. If the pixel is not visited:
   - Start DFS traversal.
   - Mark connected pixels as visited.
   - Count pixels belonging to the object.
5. Store object information.
6. Continue scanning the remaining pixels.


---

# Pixel Connectivity

The application uses **4-connected neighbourhood**.

Each pixel is connected with:

```
        Up

        |
Left -- Pixel -- Right

        |
       Down

```

Only horizontal and vertical neighbouring pixels are considered connected.


---

# Object Statistics

## Number of Objects

The total number of connected components detected in the binary image.

Example:

```
Number of Objects = 10
```


## Largest Object

The object containing the maximum number of connected pixels.

Example:

```
Largest Object = 2500 pixels
```


## Average Object Size

The average number of pixels per detected object.

Formula:

```
Average Object Size = Total Object Pixels / Number of Objects
```


Example:

```
Average Size = 450 pixels
```


## Processing Time

The execution time required for DFS processing.

Measured using:

```
std::chrono::high_resolution_clock
```

Example:

```
Processing Time = 15 ms
```


---

# Installation and Setup

## Requirements

Install the following:

- Qt Framework
- C++ Compiler
- CMake
- OpenCV


---

# Build Instructions

Clone the repository:

```bash
git clone https://github.com/yourusername/DFS_Image_Processing.git
```

Go to project directory:

```bash
cd DFS_Image_Processing
```

Create build directory:

```bash
mkdir build
cd build
```

Configure project:

```bash
cmake ..
```

Build project:

```bash
make
```

Run application:

```bash
./DFS_Image_Processing
```

---

# Application Usage

## 1. Load Image

Click the:

```
Load Image
```

button and select an image file.

The selected image will appear in the original image display area.


---

## 2. Process Image

Click:

```
Process
```

The application will:

1. Convert image to grayscale.
2. Apply thresholding.
3. Generate a binary image.
4. Execute DFS object detection.
5. Display object statistics.


---

## 3. View Results

The result panel displays:

```
Number of Objects

Largest Object

Average Object Size

Processing Time

```


---

# Example Output

```
Results

Number of Objects:
8

Largest Object:
1240 pixels

Average Size:
340 pixels

Processing Time:
12 ms

```

---

# Future Improvements

Possible improvements:

- 8-connected component detection
- Object boundary extraction
- Object coloring
- Histogram processing
- Noise removal filters
- Edge detection algorithms
- Morphological image processing
- OpenCV optimized processing
- Machine learning based segmentation


---

# Learning Objectives

This project demonstrates:

- Digital image processing concepts
- Pixel manipulation using QImage
- Binary image segmentation
- Connected component analysis
- DFS graph traversal algorithm
- Qt GUI application development
- C++ software design principles


---

# Author

**Ravindu Madusanka**

---

# License

This project is developed for educational and research purposes.
