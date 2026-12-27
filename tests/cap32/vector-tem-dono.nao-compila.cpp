// O vector cuida da própria quantidade: ninguém muda o size por fora. O compilador recusa.
#include <vector>
using namespace std;

int main() {
    vector<int> casas = {22, 18};
    casas.size() = 0;
}
