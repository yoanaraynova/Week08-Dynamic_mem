// ConsoleApplication1.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;


/*
Задача 5)
Да се напише функция, която по даден масив от дробни числа (и неговият размер)
намира индекса на последния негов елемент, който е равен на средното аритметично
от неговите съседни елементи (крайните елементи имат само по един съседен).
Ако такъв елемент не съществува, да се връща 1.
*/
int findLastIndex(const double* arr, int size)
{
    if (arr == nullptr || size < 2)
        return 1;

    const double EPS = 1e-9;
    int index = 1;

    for (int i = 0; i < size; i++)
    {
        double average = 0.0;

        if (i == 0)
            average = arr[i + 1];
        else if (i == size - 1)
            average = arr[i - 1];
        else
            average = (arr[i - 1] + arr[i + 1]) / 2.0;

        if (fabs(arr[i] - average) < EPS)
            index = i;
    }

    return index;
}

int main()
{
    int size;

    cout << "Enter size: ";
    cin >> size;

    if (size <= 0)
        return 0;

    double* arr = new double[size];

    cout << "Enter elements: ";
    for (int i = 0; i < size; i++)
        cin >> arr[i];

    cout << "Index: " << findLastIndex(arr, size) << endl;

    delete[] arr;

    return 0;
}




/*
Задача 6)
Да се напише функция, която по даден масив от цели числа (и неговият размер)
и цяло число n, премахва от масива всички срещания на даденото число.
Ако има премахнати елементи, функцията връща true, в противен случай,
ако елементът със стойност n не се среща в дадения масив, функцията връща false.
*/
bool removeNumber(int*& arr, int& size, int n)
{
    if (arr == nullptr || size <= 0)
        return false;

    int count = 0;

    for (int i = 0; i < size; i++)
    {
        if (arr[i] != n)
        {
            arr[count] = arr[i];
            count++;
        }
    }

    if (count == size)
        return false;

    int* newArr = (count > 0) ? new int[count] : nullptr;

    for (int i = 0; i < count; i++)
        newArr[i] = arr[i];

    delete[] arr;

    arr = newArr;
    size = count;

    return true;
}

int main()
{
    int size, n;

    cout << "Enter size: ";
    cin >> size;

    if (size <= 0)
        return 0;

    int* arr = new int[size];

    cout << "Enter elements: ";
    for (int i = 0; i < size; i++)
        cin >> arr[i];

    cout << "Enter number to remove: ";
    cin >> n;

    if (removeNumber(arr, size, n))
        cout << "true" << endl;
    else
        cout << "false" << endl;

    cout << "New array: ";
    for (int i = 0; i < size; i++)
        cout << arr[i] << " ";
    cout << endl;

    delete[] arr;

    return 0;
}

/*
Задача 7)
Напишете програма, която:
1. Напишете програма, която създава двумерен динамичен масив от тип int. Нека е с произволни числа от интервала [-50, 50]
2. Напишете функция, която извежда съответната матрица в конзолата.
3. Направете две функции sumByRow и sumByCol, които връщат от своя страна едномерен масив със съответните сборове на редове и колони. Например:
``` c++
// Матрица (arr):
1  2  3 = 6
4  5  6 = 15
7  8  9 = 24
=  =  =
12 15 18
// sumByRow => 6 15 24
// sumByCol => 12 15 18
```
4. Почистете след себе си... (този път е малко повече)
*/

void printMatrix(int** arr, int rows, int cols)
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
            cout << arr[i][j] << "\t";

        cout << endl;
    }
}

int* sumByRow(int** arr, int rows, int cols)
{
    int* sums = new int[rows];

    for (int i = 0; i < rows; i++)
    {
        sums[i] = 0;

        for (int j = 0; j < cols; j++)
            sums[i] += arr[i][j];
    }

    return sums;
}

int* sumByCol(int** arr, int rows, int cols)
{
    int* sums = new int[cols];

    for (int j = 0; j < cols; j++)
    {
        sums[j] = 0;

        for (int i = 0; i < rows; i++)
            sums[j] += arr[i][j];
    }

    return sums;
}

int main()
{
    srand(static_cast<unsigned int>(time(nullptr)));

    int rows, cols;

    cout << "Enter rows: ";
    cin >> rows;

    cout << "Enter columns: ";
    cin >> cols;

    if (rows <= 0 || cols <= 0)
        return 0;

    int** arr = new int* [rows];

    for (int i = 0; i < rows; i++)
        arr[i] = new int[cols];

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
            arr[i][j] = rand() % 101 - 50;
    }

    cout << "\nMatrix:\n";
    printMatrix(arr, rows, cols);

    int* rowSums = sumByRow(arr, rows, cols);

    cout << "\nSum by rows: ";
    for (int i = 0; i < rows; i++)
        cout << rowSums[i] << " ";

    int* colSums = sumByCol(arr, rows, cols);

    cout << "\nSum by columns: ";
    for (int i = 0; i < cols; i++)
        cout << colSums[i] << " ";

    cout << endl;

    delete[] rowSums;
    delete[] colSums;

    for (int i = 0; i < rows; i++)
        delete[] arr[i];

    delete[] arr;

    return 0;
}


/*
Задача 8)
Напишете програма, която:
1. Съдържа функцията int* createArray(int size), която създава динамичен масив с големина size. Функцията връща указател към масива.
2. Съдържа функция void initArray(int* arr, int size), която задава стойностите на arr.
3. Използвайки 1. и 2. напишете функция int* createInitArray(int size), която приема и връща указател към вече инициализиран масив с дължина size.
4. void printArray(int* arr, int size)
5. void freeArray(int* arr), която деалокира паметта.
6. В мейна използвайте съответните функции, за да направите масив с въведена от потребителя дължина. Нека той се изведе на системния изход.
Нека се преинициализира на същия адрес нов масив с друга големина (отново въведена от потребителя) и отново да се изведе.
*/
int* createArray(int size)
{
    if (size <= 0)
        return nullptr;

    return new int[size];
}

void initArray(int* arr, int size)
{
    if (arr == nullptr)
        return;

    for (int i = 0; i < size; i++)
    {
        cout << "arr[" << i << "] = ";
        cin >> arr[i];
    }
}

int* createInitArray(int size)
{
    int* arr = createArray(size);
    initArray(arr, size);

    return arr;
}

void printArray(const int* arr, int size)
{
    for (int i = 0; i < size; i++)
        cout << arr[i] << " ";

    cout << endl;
}

void freeArray(int* arr)
{
    delete[] arr;
}

int main()
{
    int size;

    cout << "Enter first size: ";
    cin >> size;

    if (size <= 0)
        return 0;

    int* arr = createInitArray(size);

    cout << "First array: ";
    printArray(arr, size);

    freeArray(arr);
    arr = nullptr;

    cout << "\nEnter second size: ";
    cin >> size;

    if (size <= 0)
        return 0;

    arr = createInitArray(size);

    cout << "Second array: ";
    printArray(arr, size);

    freeArray(arr);
    arr = nullptr;

    return 0;
}


/*
BONUS:
Да се напише функция, която по даден масив от цели числа (и неговия размер)
и цяло число, търси (по възможност двоично) числото в масива и ако го намери,
връща указател към първото му срещане, в противен случай връща NULL.
*/
int* binarySearchFirst(int* arr, int size, int n)
{
    if (arr == NULL || size <= 0)
        return NULL;

    int left = 0;
    int right = size - 1;

    while (left <= right)
    {
        int mid = left + (right - left) / 2;

        if (arr[mid] == n)
        {
            if (mid == 0 || arr[mid - 1] != n)
                return &arr[mid];

            right = mid - 1;
        }
        else if (arr[mid] < n)
        {
            left = mid + 1;
        }
        else
        {
            right = mid - 1;
        }
    }

    return NULL;
}

int main()
{
    int size, n;

    cout << "Enter size: ";
    cin >> size;

    if (size <= 0)
        return 0;

    int* arr = new int[size];

    cout << "Enter sorted elements: ";
    for (int i = 0; i < size; i++)
        cin >> arr[i];

    cout << "Enter number to search: ";
    cin >> n;

    int* result = binarySearchFirst(arr, size, n);

    if (result != NULL)
    {
        cout << "Number found: " << *result << endl;
        cout << "Index: " << result - arr << endl;
    }
    else
    {
        cout << "NULL" << endl;
    }

    delete[] arr;

    return 0;
}


// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
