#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

FILE *datafile;

int main(void) {
  datafile = fopen ("GlobalTemperatures.csv", "r");
  
  //array to store the data
  double monthly[3194][7];

  //starts the row counter at -1, so that the first line in the data file (the headers) is ignored
  int row = -1;
  char line[3194];
  
  //loop that reads each line of the file, storing the important data
  while (fgets(line, 3194, datafile)){
    char *token = strtok(line, ",");
    token = strtok(NULL, ",");
    //fills the first column of the array with an increasing integer (representing the month number, where 1 is jan 1750)
    monthly[row][0] = row + 1;
    //stores the data after the first comma into the second column of the array (average land temperature measured that month)
    monthly[row][1] = atof(token);
    //stores the data after the second comma into the third column of the array (uncertainty of the average land temperature measured that month)
    token = strtok(NULL, ",");
    monthly[row][2] = atof(token);
    //stores the data after the third comma into the fourth column of the array (maximum land temperature measured that month)
    token = strtok(NULL, ",");
    monthly[row][3] = atof(token);
    //skips one comma, so the data after the fifth comma is stored into the fifth column of the array (minimum land temperature measured that month)
    token = strtok(NULL, ",");
    token = strtok(NULL, ",");
    monthly[row][4] = atof(token);
    //skips one comma again, so the data after the seventh comma is stored into the sixth column ofthe array (average land and ocean temperature measured that month)
    token = strtok(NULL, ",");
    token = strtok(NULL, ",");
    monthly[row][5] = atof(token);
    //places a null character to mark the end of the array
    monthly[row][6] = '\0';
    row++;
  }
  fclose(datafile);

  /*array "key" 
  0: month number (1 = jan 1750)
  1: avg land temp
  2: uncertainty in avg land temp
  3: max land temp
  4: min land temp
  5: avg land & ocean temp
  */

  //PROBLEM #1
  double yavg = 0;
  row = 0;
  //declares array to store the yearly land temperature averages
  double yearly[256][5];
  //for loop that repeats for the number of years + 1, storing each average
  for (int i = 0; i < 256; i++){
    int j = 0;
    row = 120 + i*12;
    //while loop bounded by the number of months in a year and the "monthly" array size
    while ((row + j) < 3194 && j < 12){
        //adds every 12 monthly temperature values
        yavg += monthly[row + j][1];
        j++;
    }

    //dividing the sum of temperatures by the number of months  
    yavg = yavg/12;
    //storing the year value into the first column of the array
    yearly[i][0] = 1760 + i;
    //storign the average yearly temperature into the second column of the array
    yearly[i][1] = yavg;
    //reseting the average temperature variable for the next year
    yavg = 0;

  }

/*
  //Displays a title and table headings for the output
  printf("PROBLEM #1\nAverage Annual Land Temperature\n");
  printf("%-6s%s\n", "Year", "Avg Land Temp (C)");
  
  //for loop that displays each annual average temperature
  for (int i = 0; i < 256 ; i++) {
    printf("%-6d%lf\n", (int)yearly[i][0], yearly[i][1]);
  }
*/

  //END OF PROBLEM #1

  
  //PROBLEM #2
  double centavg = 0;
  //array to store the average temperature for each century
  double century[4][2];
  //variable to be used to start reading the initially stored data from the year 1760
  int x = 120;

  //while loop that calculates the sum of temperatures from the start of 1760 to the end of 1799
  while (x < (120 + 12*40)){
    centavg += monthly[x][1];
    x++;
  }
  //stores the "century" value into the first column of the array 
  century[0][0] = 1700;
  //divides the sum of temperatures by the number of temperature, and stores it into the second column of the array
  century[0][1] = centavg/(12*40);
  //resets the average temperature variable for the next century
  centavg = 0;

  //while loop that calculates the sum of temperatures from the start of 1800 to the end of 1899
  while (x < (120 + 12*40 + 12*100)){
    centavg += monthly[x][1];
    x++;
  }
  //stores the "century" value into the first column of the array 
  century[1][0] = 1800;
  //divides the sum of temperatures by the number of temperature, and stores it into the second column of the array
  century[1][1] = centavg/(12*100);
  //resets the average temperature variable for the next century
  centavg = 0;

  //while loop that calculates the sum of temperatures from the start of 1900 to the end of 1999
  while (x < (120 + 12*40 + 2*12*100)){
    centavg += monthly[x][1];
    x++;
  }
  //stores the "century" value into the first column of the array 
  century[2][0] = 1900;
  //divides the sum of temperatures by the number of temperature, and stores it into the second column of the array
  century[2][1] = centavg/(12*100);
  //resets the average temperature variable for the next century
  centavg = 0;

  //while loop that calculates the sum of temperatures from the start of 2000 to the end of 2015
  while (x < (121 + 12*40 + 2*12*100 + 12*15)){
    centavg += monthly[x][1];
    x++;
  }
  //stores the "century" value into the first column of the array 
  century[3][0] = 2000;
  //divides the sum of temperatures by the number of temperature, and stores it into the second column of the array
  century[3][1] = centavg/(12*15);

/*
  //displays a title declaring the problem number
  printf("\n\nPROBLEM #2");
  //for loop that declares the century (ex. 1700s, 1800s ...) and the average recorded temperature
  for (int i = 0; i < 4 ; i++) {
    printf("\nThe average land temperature in the %ds was %lf", (int)century[i][0], century[i][1]);
  }
*/
  //END OF PROBLEM #2


  //PROBLEM #3
  double mavg = 0;
  //array to store the average recorded temperature for each month (across all years)
  double monthavg[12][2];
  //variable used to start reading the initial array from the year 1900
  row = 150*12;
  int row1 = 0;
  
  //while loop that repeats for each monthly average
  while (row1 < 12){
    //while loop that takes the sum of all instances of a given month (ex. sum of temperature of march)
    while (row < (3194)){
      //adds each temperature to the variable
      mavg += monthly[row + row1][1];
      //skips 12 months (1 year) to the next instance of the month
      row += 12;
    }

    //stores the month number in the first column of the array (ex. january = 1)
    monthavg[row1][0] = row1 + 1;
    //divides the sum of temperatures by the number of years + 1 to find the average, and stores it in the second column of the array
    monthavg[row1][1] = mavg/(116);
    //resets the average temperature for the next month
    mavg = 0;
    //restarts the "reading" variable to the year 1900
    row = 150*12;
    //increases the month number
    row1++;
  }

/*  
  //displays a title & headers
  printf("\n\n\nPROBLEM #3\nAverage Monthly temperatures Between 1900 and 2015\n");
  printf("%-7s%s\n", "Month", "Avg Temp (C)");
  //for loop that displays each month number and its average temperature
  for (int i = 0; i < 12 ; i++) {
    printf("%-7d%lf\n", (int)monthavg[i][0], monthavg[i][1]);
  }
*/

  //END OF PROBLEM #3

  //PROBLEM #4

  double max = monthly[0][1];
  double comp = 0;
  int yearmax, monthmax;
  //for loop that finds the maximum recorded temperature in the initial array
  for (int i = 0; i < 3194; i++){
    comp = monthly[i][1];
    //compares each value to the "current" maximum, and replaces the current maximum with it if it is higher
    if (comp > max){
      max = comp;
      //stores the month number
      monthmax = i + 1;
    }
  }

  //calculates the year based on the month number
  yearmax = 1750 + monthmax/12;
  //calculates the "actual" month using the month and year number (finds month within the year rather than month since 1750)
  monthmax = monthmax - (yearmax-1750)*12;

  double min = monthly[0][1];
  comp = 0;
  int yearmin, monthmin;
  //for loop that finds the minimum recorded temperature in the initial array
  for (int i = 0; i < 3194; i++){
    comp = monthly[i][1];
    //compares each value to the "current" minimum, and replaces the current minimum with it if it is lower
    if (comp < min){
      min = comp;
      //stores the month number
      monthmin = i + 1;
    }
  }

  //calculates the year based on the month number
  yearmin = 1750 + monthmin/12;
  //calculates the "actual" month using the month and year number (finds month within the year rather than month since 1750)
  monthmin = monthmin - (yearmin-1750)*12;

 /*
  //displays a title and declares the hottest and coldest recorded months, as well as the date recorded in (M/YYYY) format
  printf("\n\nPROBLEM #4\n");
  printf("The hottest recored month was %.3lf degrees celsius in (M/YYYY) %d/%d\n", max, monthmax, yearmax);
  printf("The coldest recored month was %.2lf degrees celsius in (M/YYYY) %d/%d\n", min, monthmin, yearmin);
*/
  
  //END OF PROBLEM #4


  //PROBLEM #5
  comp = 0;
  int ymax, ymin;
  double ytmax, ytmin;

  ytmax = yearly[0][1];
  //for loop that finds the maximum recorded temperature in the yearly array
  for (int i = 0; i < 256; i++){
    comp = yearly[i][1];
    //compares each temperature value to the "current" maximum, setting them as the new current maximum if they are higher
    if (comp > ytmax){
      ytmax = comp;
      //stores the location of the year
      ymax = i;
    }
  }

  //finds the maximum temperature and its year in the yearly array, storing it in a variable
  ymax = yearly[ymax][0];

  ytmin = yearly[0][1];
  //for loop that finds the minimum recorded temperature in the yearly array
  for (int i = 0; i < 256; i++){
    comp = yearly[i][1];
    //compares each temperature value to the "current" maximum, setting them as the new current maximum if they are higher
    if (comp < ytmin){
      ytmin = comp;
      //stores the location of the year
      ymin = i;
    }
  }

  //finds the minimum temperature and its year in the yearly array, storing it in a variable
  ymin = yearly[ymin][0];


  //displays a title and declares the hottest and coldest average annual temperatures, as well as their year 
  printf("\n\nPROBLEM #5\n");
  printf("The hottest recored year was %lf degrees celsius in %d\n", ytmax, ymax);
  printf("The coldest recored year was %lf degrees celsius in %d\n", ytmin, ymin);


  //END OF PROBLEM #5

  //PROBLEM #10
  mavg = 0;
  double monthavg1[12][2];
  row = 250*12;
  int r = 0;
  
  while (r < 12){
    while (row < (3194)){
      mavg += monthly[row + r][1];
      row += 12;
    }

    monthavg1[r][0] = r + 1;
    monthavg1[r][1] = mavg/(16);
    mavg = 0;
    row = 250*12;
    r++;
  }
  
  printf("\n\n\nPROBLEM #3\nAverage Monthly temperatures Between 1900 and 2015\n");
  printf("%-7s%s\n", "Month", "Avg Temp (C)");
  for (int i = 0; i < 12 ; i++) {
    printf("%-7d%lf\n", (int)monthavg1[i][0], monthavg1[i][1]);
  }

  return 0;
}