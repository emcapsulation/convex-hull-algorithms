# Convex Hull Algorithm Visualisations
This repo includes code for algorithms used to find the convex hull of a set 
of input points in two dimensions. 

The implementations log each step in a CSV file. Then those steps can be 
visualised by animating them in Matplotlib.

This code is provided "as is" for educational purposes! :)

# Running the Code
First, run the C++ code. This will log each step into the CSV files. You can
see the selected points in the CSV files by scrolling to the bottom where it
says "OUTPUT".

First time / build:
```
cmake -S . -B build
cmake --build build
```

Subsequent times / run the code:
```
./build/ConvexHullAlgorithms
```

Note that if you're using Windows I think it drops the CSV files into a 
slightly different path than what the Python scripts expect. So you can adjust
the Python scripts as needed.

You can then visualise the algorithms by plotting them in Matplotlib!

First time:
```
cd visualisation
python -m venv .venv
source .venv/bin/activate
python -m pip install matplotlib
```

Subsequent times:
```
cd visualisation
source .venv/bin/activate
python jarvis_march_angle.py
python jarvis_march_cross_product.py
```

# Algorithms
So far, this repo only includes two implementations of the Gift Wrapping 
Algorithm (Jarvis March).

## Gift Wrapping Algorithm
The Gift Wrapping Algorithm (also known as Jarvis March) selects each point by 
finding the one which sits at the smallest counterclockwise rotation from the 
direction of the previous hull edge.

This contains two implementations of this algorithm. The 2D Cross Product 
approach measured faster in tests.

Both implementations start by selecting the point with the smallest 
y-coordinate (breaking ties by x-coordinate). This is guaranteed to be on the 
boundary of the convex hull.

### Gift Wrapping - Smallest Angle Approach
Each subsequent point is found by selecting the point which requires the 
smallest counterclockwise rotation from the direction of the previous hull 
edge. 

This angle is computed by considering the angle which the previous 
hull edge makes with the positive x-axis, and then finding its difference 
with the counterclockwise rotation which the candidate point makes from the 
positive x-axis.

### Gift Wrapping - 2D Cross Product Approach
Each subsequent point is selected using an Orientation Test with the 2D Cross 
Product. An arbitrary return point is selected. Then for each candidate point,
the 2D cross product is computed between the line segments connecting: the 
current point and the return point, and the current point and the candidate 
point.

If this 2D cross product yields a negative result, it implies the candidate 
point is a clockwise turn from the line segment to the current return point.
So, the return point should be updated to be the candidate point instead!

The last return point remaining is then added to the hull as the next point.

# Limitations
* Duplicate points in the input are removed before running these algorithms.
* Floating point precision issues - may need to add a small epsilon tolerance value for numeric comparisons.