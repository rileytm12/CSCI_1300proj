#include <iostream>
using namespace std;
/*
Split funcion 
1. Loops through the input string 
2. looks for a separator or the end of the string 
3. Adds the temp string to the array when a separator is found 
4. Adds the character to the temp string if a separator is not found
5. Checks that the array is big enough 
*/
int split(string input_string, char separator, string arr[], int arr_size)
{
    string temp;
    int index = 0;
    int num_splits = 0;
    //Loops through the input string 
    for (int i = 0; i <= input_string.length(); i++)
    {
        //looks for a separator or the end of the string 
        if (input_string[i] == separator || input_string[i] == input_string[input_string.length()])
        {
            //Adds the temp string to the array when a separator is found 
            arr[index] = temp;
            temp = "";
            index++;
            num_splits++;
        }
        else 
        {
            //Adds the character to the temp string if a separator is not found
            temp += input_string[i];
        }
    }
    //Checks that the array is big enough 
    if (num_splits > arr_size)
    {
        num_splits = -1;
    }
    //Checks if the string in empty
    if (input_string.length() == 0)
    {
        num_splits = 0;
    }
    return num_splits;
}