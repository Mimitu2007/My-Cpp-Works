#include <iostream>
using namespace std;

struct Device {
    int power;
    Device* left, * right;
};

Device* createDevice(int p) {
    Device* d = new Device;
    d->power = p;
    d->left = d->right = nullptr;
    return d;
}

Device* findOrAddDevice(Device* root, int targetPower) {
    if (root == nullptr) {
        cout << " -> (Додано новий пристрій: " << targetPower << ")";
        return createDevice(targetPower);
    }

    cout << root->power;

    if (targetPower == root->power) {
        cout << " (Прилад знайдено!)";
        return root;
    }

    cout << " -> ";
    if (targetPower < root->power) {
        root->left = findOrAddDevice(root->left, targetPower);
    }
    else {
        root->right = findOrAddDevice(root->right, targetPower);
    }
    return root;
}

int main() {
    Device* root = createDevice(50);
    root->left = createDevice(25);
    root->right = createDevice(75);
    root->left->left = createDevice(10);

    int testPowers[] = { 10, 85, 25 };

    for (int p : testPowers) {
        cout << "Пошук приладу " << p << ": ";
        root = findOrAddDevice(root, p);
        cout << endl;
    }

    return 0;
}