# Calendar

A perpetual Julian-Gregorian calendar for DOS

![The DOS calendar shows October 1582, with Thursday the 4th followed by Friday the 15th.](screenshot.png)

Both programs display a month in an 80-column text-mode grid with Spanish labels.
`CALE3.EXE` opens on the current month and marks holidays from `FESTIVOS.DAT`.
`CALEND.EXE` prompts for a month and year and displays the plain calendar.

## Run it

Run either executable from this directory with [DOSBox Staging](https://www.dosbox-staging.org/).

```sh
dosbox CALE3.EXE
```

Use the left and right arrow keys to change the month and the up and down arrow keys to
change the year. Press F3 to enter a month and year, or Esc to exit. Try October 1582 to
see the Julian-Gregorian cutover.

## Source

`CALE3.CPP` and `CALEND.C` contain the two implementations. `FESTIVOS.DAT` supplies the
fixed holidays for `CALE3`.

To build the programs, set up Turbo C++ 3.0 and run these commands in DOS.

```bat
TCC -ms -2 -O CALE3.CPP
TCC -ms -2 -O CALEND.C
```

See the [Early Work project page](https://kronuz.com/projects/early-work/calendar/).
