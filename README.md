# LINEST for NumWorks

Have you ever wished to have additional linear regression information on your NumWorks calculator instead of using MS Excel? -Uhm, no.- Then try out this fancy app!

## Linest app for Epsilon

This is an app for the [NumWorks calculator](https://www.numworks.com/) which gives you additional information about the linear regression (least squares method) of a dataset, including the variances of the coefficients.

> [!Important]
> The app isn't finished yet, however you can test the [Python script](#the-python-script).

### Build the app

To build this app, you will need to install the [embedded ARM toolchain](https://developer.arm.com/Tools%20and%20Software/GNU%20Toolchain) and [Node.js](https://nodejs.org/en/). The C SDK for Epsilon apps is shipped as an npm module called [nwlink](https://www.npmjs.com/package/nwlink) that will automatically be installed at compile time.

```shell
brew install numworks/tap/arm-none-eabi-gcc node # Or equivalent on your OS
make
```

You should now have a `target/Linest.nwa` file that you can distribute! Anyone can now install it on their calculator from the [NumWorks online uploader](https://my.numworks.com/apps).

### Run the app locally

To run the app on your development machine, you can use the following command

```shell
# Now connect your NumWorks calculator to your computer using the USB cable
make run
```

## Python script

Example data menu | Example linest menu
:---: | :---:
![Example data menu](./Media/Sreenshot_data.png) | ![Example linest menu](./Media/Screenshot_LINEST.png)

This simple Python script is *supposed* to give additional information about the linear regression (least squares method) of a dataset, including the variances of the coefficients.

> [!Warning]
> The Python script works fine on the kandinsky emulator for PC, however, when testing on the real calculator, it fails with a `Memory error`. (Apparently I used too large objects...)
> Therefore it would be better to use NumWorks applications for this. The result would be neater, however the code has to be "translated" into C++ for NWA...


## To do

 - [ ] Convert script into a C++ script for NWA apps
 - [ ] Do the Grapher part
 - [ ] interpret math (more than just digits)

## Trademarks

NumWorks is a registered trademark.
