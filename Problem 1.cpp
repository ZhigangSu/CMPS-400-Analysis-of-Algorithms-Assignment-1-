#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
using namespace std;

struct SearchResult
{
    int index;
    int comparisons;
    bool found;
};

struct SortResult
{
    int comparisons;
    int dataMoves;
};

struct Dataset
{
    int id;
    int values[100];
    int original[100];
    int size;
    bool isSorted;
};

int generateUniqueID(int usedIDs[], int& usedCount);
bool checkSorted(const int arr[], int n);
void copyArray(int dest[], const int src[], int n);
void displayArray(const int arr[], int n);
SearchResult linearSearch(const int arr[], int n, int target);
SearchResult binarySearch(const int arr[], int n, int target);
SortResult selectionSort(int arr[], int n);
SortResult insertionSort(int arr[], int n);
void pauseScreen();
void showMenu();
void createDataset(Dataset& data, bool& hasDataset, int usedIDs[], int& usedCount);
void displayCurrentDataset(const Dataset& data, bool hasDataset);
void runLinearSearch(const Dataset& data, bool hasDataset);
void runBinarySearch(const Dataset& data, bool hasDataset);
void runSelectionSort(Dataset& data, bool hasDataset);
void runInsertionSort(Dataset& data, bool hasDataset);
void restoreOriginalDataset(Dataset& data, bool hasDataset);

int main()
{
    Dataset data;
    bool hasDataset = false;

    int usedIDs[1000];
    int usedCount = 0;

    srand((unsigned int)time(0));

    int choice;

    do
    {
        showMenu();
        cout << "Choice: ";
        cin >> choice;

        while (cin.fail())
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Enter a number: ";
            cin >> choice;
        }

        cout << endl;

        switch (choice)
        {
        case 1:
            createDataset(data, hasDataset, usedIDs, usedCount);
            break;
        case 2:
            displayCurrentDataset(data, hasDataset);
            break;
        case 3:
            runLinearSearch(data, hasDataset);
            break;
        case 4:
            runBinarySearch(data, hasDataset);
            break;
        case 5:
            runSelectionSort(data, hasDataset);
            break;
        case 6:
            runInsertionSort(data, hasDataset);
            break;
        case 7:
            restoreOriginalDataset(data, hasDataset);
            break;
        case 0:
            cout << "Thank you for using the Algorithm Workbench!" << endl;
            cout << "Goodbye!" << endl;
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
            pauseScreen();
        }

    } while (choice != 0);

    return 0;
}

void showMenu()
{
    cout << "*************** Algorithm Workbench ***************" << endl;
    cout << "Type a number to choose an action:" << endl;
    cout << "1- Create a new dataset" << endl;
    cout << "2- Display the current dataset" << endl;
    cout << "3- Perform Linear Search" << endl;
    cout << "4- Perform Binary Search" << endl;
    cout << "5- Sort using Selection Sort" << endl;
    cout << "6- Sort using Insertion Sort" << endl;
    cout << "7- Restore the original unsorted dataset" << endl;
    cout << "0- Exit" << endl;
}

int generateUniqueID(int usedIDs[], int& usedCount)
{
    int id;
    bool duplicate;

    do
    {
        duplicate = false;
        id = 10000 + rand() % 90000;

        for (int i = 0; i < usedCount; i++)
        {
            if (usedIDs[i] == id)
            {
                duplicate = true;
            }
        }

    } while (duplicate);

    usedIDs[usedCount] = id;
    usedCount++;

    return id;
}

bool checkSorted(const int arr[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        if (arr[i] > arr[i + 1])
        {
            return false;
        }
    }

    return true;
}

void copyArray(int dest[], const int src[], int n)
{
    for (int i = 0; i < n; i++)
    {
        dest[i] = src[i];
    }
}

void displayArray(const int arr[], int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << arr[i];

        if (i < n - 1)
        {
            cout << " ";
        }
    }
    cout << endl;
}

SearchResult linearSearch(const int arr[], int n, int target)
{
    SearchResult result;
    result.index = -1;
    result.comparisons = 0;
    result.found = false;

    for (int i = 0; i < n; i++)
    {
        result.comparisons++;

        if (arr[i] == target)
        {
            result.index = i;
            result.found = true;
            return result;
        }
    }

    return result;
}

SearchResult binarySearch(const int arr[], int n, int target)
{
    SearchResult result;
    result.index = -1;
    result.comparisons = 0;
    result.found = false;

    int left = 0;
    int right = n - 1;
    int mid;

    while (left <= right)
    {
        mid = (left + right) / 2;
        result.comparisons++;

        if (arr[mid] == target)
        {
            result.index = mid;
            result.found = true;
            return result;
        }
        else if (arr[mid] < target)
        {
            left = mid + 1;
        }
        else
        {
            right = mid - 1;
        }
    }

    return result;
}

SortResult selectionSort(int arr[], int n)
{
    SortResult result;
    result.comparisons = 0;
    result.dataMoves = 0;

    int minIndex;
    int temp;

    for (int i = 0; i < n - 1; i++)
    {
        minIndex = i;

        for (int j = i + 1; j < n; j++)
        {
            result.comparisons++;

            if (arr[j] < arr[minIndex])
            {
                minIndex = j;
            }
        }

        if (minIndex != i)
        {
            temp = arr[i];
            arr[i] = arr[minIndex];
            arr[minIndex] = temp;
            result.dataMoves++;
        }
    }

    return result;
}

SortResult insertionSort(int arr[], int n)
{
    SortResult result;
    result.comparisons = 0;
    result.dataMoves = 0;

    int key;
    int j;

    for (int i = 1; i < n; i++)
    {
        key = arr[i];
        j = i - 1;

        while (j >= 0)
        {
            result.comparisons++;

            if (arr[j] > key)
            {
                arr[j + 1] = arr[j];
                result.dataMoves++;
                j--;
            }
            else
            {
                break;
            }
        }

        arr[j + 1] = key;
        result.dataMoves++;
    }

    return result;
}

void pauseScreen()
{
    cout << endl;
    cout << "Press any key to return to Main Menu!";
    cin.ignore(10000, '\n');
    cin.get();
    cout << endl;
}

void createDataset(Dataset& data, bool& hasDataset, int usedIDs[], int& usedCount)
{
    int choice;
    int minValue;
    int maxValue;
    int temp;

    do
    {
        cout << "Enter dataset size (1-100): ";
        cin >> data.size;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(10000, '\n');
            data.size = 0;
        }

        if (data.size < 1 || data.size > 100)
        {
            cout << "Invalid size. Please enter a value from 1 to 100." << endl;
        }

    } while (data.size < 1 || data.size > 100);

    cout << "Choose input method:" << endl;
    cout << "1- Manual" << endl;
    cout << "2- Random" << endl;
    cout << "Choice: ";
    cin >> choice;

    while (choice != 1 && choice != 2)
    {
        cout << "Invalid choice. Enter 1 or 2: ";
        cin >> choice;
    }

    if (choice == 1)
    {
        for (int i = 0; i < data.size; i++)
        {
            cout << "Enter value " << i + 1 << ": ";
            cin >> data.values[i];

            while (cin.fail())
            {
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Invalid input. Enter an integer: ";
                cin >> data.values[i];
            }
        }
    }
    else
    {
        cout << "Enter minimum value: ";
        cin >> minValue;
        while (cin.fail())
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Enter an integer: ";
            cin >> minValue;
        }

        cout << "Enter maximum value: ";
        cin >> maxValue;
        while (cin.fail())
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Enter an integer: ";
            cin >> maxValue;
        }

        if (minValue > maxValue)
        {
            temp = minValue;
            minValue = maxValue;
            maxValue = temp;
        }

        for (int i = 0; i < data.size; i++)
        {
            data.values[i] = minValue + rand() % (maxValue - minValue + 1);
        }
    }

    data.id = generateUniqueID(usedIDs, usedCount);
    copyArray(data.original, data.values, data.size);
    data.isSorted = checkSorted(data.values, data.size);
    hasDataset = true;

    cout << endl;
    cout << "Great! A new dataset has been created." << endl;
    cout << "Dataset ID: " << data.id << endl;
    cout << "Size: " << data.size << endl;
    cout << "Sorted: " << (data.isSorted ? "Yes" : "No") << endl;
    cout << "Values: ";
    displayArray(data.values, data.size);

    pauseScreen();
}

void displayCurrentDataset(const Dataset& data, bool hasDataset)
{
    if (!hasDataset)
    {
        cout << "No dataset has been created yet." << endl;
        pauseScreen();
        return;
    }

    cout << "Dataset ID: " << data.id << endl;
    cout << "Size: " << data.size << endl;
    cout << "Sorted: " << (data.isSorted ? "Yes" : "No") << endl;
    cout << "Values: ";
    displayArray(data.values, data.size);

    pauseScreen();
}

void runLinearSearch(const Dataset& data, bool hasDataset)
{
    if (!hasDataset)
    {
        cout << "No dataset has been created yet." << endl;
        pauseScreen();
        return;
    }

    int target;
    SearchResult result;

    cout << "Enter target value: ";
    cin >> target;

    while (cin.fail())
    {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input. Enter an integer: ";
        cin >> target;
    }

    result = linearSearch(data.values, data.size, target);

    cout << "------ Linear Search Report ------" << endl;
    cout << "Target: " << target << endl;
    cout << "Found: " << (result.found ? "Yes" : "No") << endl;
    cout << "Index: " << result.index << endl;
    cout << "Comparisons: " << result.comparisons << endl;
    cout << "Theoretical Complexity:" << endl;
    cout << "Best Case: O(1)" << endl;
    cout << "Average Case: O(n)" << endl;
    cout << "Worst Case: O(n)" << endl;
    cout << "----------------------------------" << endl;

    pauseScreen();
}

void runBinarySearch(const Dataset& data, bool hasDataset)
{
    if (!hasDataset)
    {
        cout << "No dataset has been created yet." << endl;
        pauseScreen();
        return;
    }

    if (!data.isSorted)
    {
        cout << "Binary Search cannot run because the dataset is not sorted." << endl;
        pauseScreen();
        return;
    }

    int target;
    SearchResult result;

    cout << "Enter target value: ";
    cin >> target;

    while (cin.fail())
    {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input. Enter an integer: ";
        cin >> target;
    }

    result = binarySearch(data.values, data.size, target);

    cout << "------ Binary Search Report ------" << endl;
    cout << "Target: " << target << endl;
    cout << "Found: " << (result.found ? "Yes" : "No") << endl;
    cout << "Index: " << result.index << endl;
    cout << "Comparisons: " << result.comparisons << endl;
    cout << "Theoretical Complexity:" << endl;
    cout << "Best Case: O(1)" << endl;
    cout << "Average Case: O(log n)" << endl;
    cout << "Worst Case: O(log n)" << endl;
    cout << "----------------------------------" << endl;

    pauseScreen();
}

void runSelectionSort(Dataset& data, bool hasDataset)
{
    if (!hasDataset)
    {
        cout << "No dataset has been created yet." << endl;
        pauseScreen();
        return;
    }

    int before[100];
    SortResult result;

    copyArray(before, data.values, data.size);
    result = selectionSort(data.values, data.size);
    data.isSorted = true;

    cout << "Before Selection Sort:" << endl;
    displayArray(before, data.size);
    cout << "After Selection Sort:" << endl;
    displayArray(data.values, data.size);
    cout << "Comparisons: " << result.comparisons << endl;
    cout << "Swaps: " << result.dataMoves << endl;
    cout << "Theoretical Complexity:" << endl;
    cout << "Time Complexity: O(n^2)" << endl;
    cout << "Auxiliary Space: O(1)" << endl;

    pauseScreen();
}

void runInsertionSort(Dataset& data, bool hasDataset)
{
    if (!hasDataset)
    {
        cout << "No dataset has been created yet." << endl;
        pauseScreen();
        return;
    }

    int before[100];
    SortResult result;

    copyArray(before, data.values, data.size);
    result = insertionSort(data.values, data.size);
    data.isSorted = true;

    cout << "Before Insertion Sort:" << endl;
    displayArray(before, data.size);
    cout << "After Insertion Sort:" << endl;
    displayArray(data.values, data.size);
    cout << "Comparisons: " << result.comparisons << endl;
    cout << "Data Moves: " << result.dataMoves << endl;
    cout << "Theoretical Complexity:" << endl;
    cout << "Best Case: O(n)" << endl;
    cout << "Average Case: O(n^2)" << endl;
    cout << "Worst Case: O(n^2)" << endl;
    cout << "Auxiliary Space: O(1)" << endl;

    pauseScreen();
}

void restoreOriginalDataset(Dataset& data, bool hasDataset)
{
    if (!hasDataset)
    {
        cout << "No dataset has been created yet." << endl;
        pauseScreen();
        return;
    }

    copyArray(data.values, data.original, data.size);
    data.isSorted = checkSorted(data.values, data.size);

    cout << "Original dataset restored successfully!" << endl;
    cout << "Dataset ID: " << data.id << endl;
    cout << "Restored contents: ";
    displayArray(data.values, data.size);
    cout << "Sorted: " << (data.isSorted ? "Yes" : "No") << endl;

    pauseScreen();
}