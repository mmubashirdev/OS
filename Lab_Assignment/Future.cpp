#include <iostream>
using namespace std;

int main()
{
  int n, blocks;

  cout << "Enter number of pages: ";
  cin >> n;

  int pages[100];

  cout << "Enter pages: ";

  for (int i = 0; i < n; i++)
  {
    cin >> pages[i];
  }

  cout << "Enter number of blocks: ";
  cin >> blocks;

  int memory[100];
  int size = 0;

  int faults = 0;

  for (int i = 0; i < n; i++)
  {

    int page = pages[i];
    bool found = false;
    for (int j = 0; j < size; j++)
    {

      if (memory[j] == page)
      {
        found = true;
      }
    }
    if (!found)
    {

      faults++;

      if (size < blocks)
      {

        memory[size] = page;
        size++;
      }

      else
      {

        int farthest = -1;
        int index = 0;

        for (int j = 0; j < blocks; j++)
        {

          int nextUse = 100;

          for (int k = i + 1; k < n; k++)
          {

            if (memory[j] == pages[k])
            {
              nextUse = k;
              break;
            }
          }

          if (nextUse > farthest)
          {
            farthest = nextUse;
            index = j;
          }
        }

        memory[index] = page;
      }

      cout << "Page " << page << " = Fault" << endl;
    }
    else
    {
      cout << "Page " << page << " = Hit" << endl;
    }
    cout << "Blocks: ";

    for (int j = 0; j < size; j++)
    {
      cout << memory[j] << " ";
    }

    cout << endl;
  }

  cout << "\nTotal Page Faults = " << faults << endl;

  return 0;
}