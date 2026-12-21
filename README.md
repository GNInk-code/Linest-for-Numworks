# LINEST for Numorks

Example data menu | Example linest menu
:---: | :---:
![Example data menu](./Media/Sreenshot_data.png) | ![Example linest menu](./Media/Screenshot_LINEST.png)

This simple Python script is *supposed* to give additional information about the linear regression (least squares method) of a dataset, including the variances of the coefficients.

> [!Warning]
> The Python script works fine on the kandinsky emulator for PC, however, when testing on the real calculator, it fails with a `Memory error`. (Apparently I used too large objects...)
> Therefore it would be better to use Numworks applications for this. The result would be neater, however the code has to be "translated" into C++ for NWA...

# The Python script

I used a parent `UI` class that stores shared properties such as the Y-intercept, the cursors, the data points.
Each menu type (3) are dedicated classes (editor, grapher, linest).

The file runs on `while True` loops that record key presses.

# To do

 - [ ] Convert script into a C++ script for NWA apps
 - [ ] Do Grapher part
 - [ ] interpret math (more than just digits)
