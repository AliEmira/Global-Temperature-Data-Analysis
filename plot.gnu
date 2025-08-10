set style data lines
set title "Spectral Energy Density Vs. Wavelength" offset 0                                                                                                                                    
set xlabel "Wavelength (micrometers)" offset 0                                                                                                           
set ylabel "Spectral Energy Density (W/m^3)" offset 0                                                                                           
plot "data.dat" using 1:2 title "3000 Kelvin" lc 1 dt 3, "data.dat" using 1:3 title "4000 Kelvin" lc 2 dt 2, "data.dat" using 1:4 title "5000 Kelvin" lc 4 dt 1