
#include <iostream>
using namespace std;

int main()
{
    int bits[] = {1, 0, 1, 1, 0, 1};
    int choice;

    cout << "\nLINE CODING TECHNIQUES\n";
    cout << "1. Unipolar NRZ\n";
    cout << "2. Polar NRZ-L\n";
    cout << "3. Polar RZ\n";
    cout << "4. Polar RZ Inverted\n";
    cout << "5. AMI\n";
    cout << "6. Bipolar Differential\n";
    cout << "7. Bipolar RZ\n";

    cout << "\nEnter your choice: ";
    cin >> choice;

    cout << "\nInput Bits: ";
    for (int b : bits)
        cout << b << " ";

    cout << "\n\n";

    switch (choice)
    {
        // 1. UNIPOLAR NRZ
        case 1:
        {
            cout << "+V ";
            for (int b : bits)
                cout << (b == 1 ? "________" : "        ");

            cout << "\n0V ";
            for (int b : bits)
                cout << (b == 0 ? "--------" : "        ");

            break;
        }

        // 2. POLAR NRZ-L
        case 2:
        {
            cout << "+V ";

    for (int b : bits)
        cout << (b == 0 ? "____    " : "        ");

    cout << "\n   ";

    for (int b : bits)
        cout << (b == 0 ? "    |   " : "        ");

    cout << "\n   +";

    for (int b : bits)
        cout << "--------";

    cout << "> Time\n";

    cout << "   ";

    for (int b : bits)
        cout << (b == 1 ? "    |   " : "        ");

    cout << "\n0V ";

    for (int b : bits)
        cout << (b == 1 ? "____    " : "        ");

    cout << "\n\n   ";

    for (int b : bits)
        cout << "  " << b << "     ";


            break;
        }

        // 3. POLAR RZ
        case 3:
        {
            cout << "+V ";

    for (int b : bits)
        cout << (b == 1 ? "____    " : "        ");

    cout << "\n   ";

    for (int b : bits)
        cout << (b == 1 ? "    |   " : "        ");

    cout << "\n0  ";

    for (int b : bits)
        cout << "________";

    cout << "\n   ";

    for (int b : bits)
        cout << (b == 0 ? "    |   " : "        ");

    cout << "\n-V ";

    for (int b : bits)
        cout << (b == 0 ? "____    " : "        ");

    cout << "\n\n   ";

    for (int b : bits)
        cout << "  " << b << "     ";

    cout << "\n";

            break;
        }

        // 4. POLAR RZ INVERTED
        case 4:
        {
            int level = -1;
            cout << "+V ";

    for (int b : bits) {
        if (b == 1)
            level = -level;

        cout << (level == 1 ? "____    " : "        ");
    }
    cout << "\n   ";
    cout << "\n0V ";

    for (int b : bits)
        cout << "--------";

    cout << "\n-V ";

    level = -1;

    for (int b : bits) {
        if (b == 1)
            level = -level;

        cout << (level == -1 ? "____    " : "        ");
    }

    cout << "\n\n   ";

    for (int b : bits)
        cout << "  " << b << "     ";
            break;
        }

        // 5. AMI
        case 5:
        {
            int level = 1;

            cout << "+V ";
            for (int b : bits)
            {
                cout << (b == 1 && level == 1 ?
                         "____    " : "        ");

                if (b == 1)
                    level = -level;
            }

            cout << "\n0V ";
            for (int b : bits)
                cout << "--------";

            level = 1;

            cout << "\n-V ";
            for (int b : bits)
            {
                cout << (b == 1 && level == -1 ?
                         "____    " : "        ");

                if (b == 1)
                    level = -level;
            }

            break;
        }

        // 6. BIPOLAR DIFFERENTIAL
        case 6:
        {
            cout << "+V ";

    for (int i = 0; i < 6; i++)
        cout << (i == 0 ? "    ____" : (bits[i] == 1 ? "____    " : "________"));

    cout << "\n   ";

    for (int i = 0; i < 6; i++)
        cout << (i == 0 || bits[i] == 1 ? "    |   " : "        ");

    cout << "\n0V ";

    for (int i = 0; i < 6; i++)
        cout << "--------";

    cout << "\n   ";

    for (int i = 0; i < 6; i++)
        cout << (i == 0 || bits[i] == 1 ? "    |   " : "        ");

    cout << "\n-V ";

    for (int i = 0; i < 6; i++)
        cout << (i == 0 ? "____    " : (bits[i] == 1 ? "    ____" : "        "));

    cout << "\n\n   ";

    for (int b : bits)
        cout << "  " << b << "     ";

            break;
        }

        // 7. BIPOLAR RZ
        case 7:
        {
            int level = 1;

    cout << "+V ";

    for (int b : bits) {
        cout << (b == 1 && level == 1 ? "__      " : "        ");
        if (b == 1)
            level = -level;
    }

    cout << "\n   ";

    level = 1;
    for (int b : bits) {
        cout << (b == 1 && level == 1 ? "  |     " : "        ");
        if (b == 1)
            level = -level;
    }

    cout << "\n0V ";

    for (int b : bits)
        cout << "--------";

    cout << "\n   ";

    level = 1;
    for (int b : bits) {
        cout << (b == 1 && level == -1 ? "  |     " : "        ");
        if (b == 1)
            level = -level;
    }

    cout << "\n-V ";

    level = 1;
    for (int b : bits) {
        cout << (b == 1 && level == -1 ? "__      " : "        ");
        if (b == 1)
            level = -level;
    }

    cout << "\n\n   ";

    cout << endl;

            break;
        }

        default:
            cout << "Invalid choice!";
            return 0;
    }

    cout << "\n\nBits: ";
    for (int b : bits)
        cout << "  " << b << "     ";

    cout << endl;

    return 0;
}
