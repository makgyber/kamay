# kamay

This is the qmk code to build the firmware.

Copy the `kamay` folder into the `keyboards` folder of your local `qmk-firmware` setup.

Run 
```
    make kamay:default
```

or 

```
qmk compile -kb kamay -km default
```


Flash by putting your RP2040-Zero into bootloader mode then copy over the generated uf2 file.


