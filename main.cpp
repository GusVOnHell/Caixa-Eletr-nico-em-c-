#include <iostream>
#include <string>
#include <vector>
using namespace std;

// ===== Classe abstrata =====
class Conta {
protected:
	string numero;
	string titular;
	double saldo;
	vector<string> historico;

public:
	Conta(string num, string nome, double valorInicial) {
		numero = num;
		titular = nome;
		saldo = valorInicial;
		historico.push_back("Conta cadastrada.");
	}

	void depositar(double valor) {
		if (valor > 0) {
			saldo = saldo + valor;
			historico.push_back("Deposito: R$ " + to_string(valor));
			cout << "Deposito realizado!\n";
		} else {
			cout << "Valor invalido!\n";
		}
	}

	double consultarSaldo() {
		return saldo;
	}

	string getNumero() {
		return numero;
	}

	void exibirHistorico() {
		cout << "\n--- HISTORICO ---\n";
		for (int i = 0; i < historico.size(); i++) {
			cout << historico[i] << endl;
		}
	}

	virtual void aplicarJuros() {
		cout << "Essa conta nao e poupanca!\n";
	}

	virtual bool sacar(double valor) = 0;
	virtual void exibirDados() = 0;

	virtual ~Conta() {}
};

// ===== Conta Corrente =====
class ContaCorrente : public Conta {
private:
	double limiteChequeEspecial;

public:
	ContaCorrente(string num, string nome, double valor, double limite)
		: Conta(num, nome, valor) {
		limiteChequeEspecial = limite;
	}

	bool sacar(double valor) {
		if (valor > 0 && valor <= saldo + limiteChequeEspecial) {
			saldo = saldo - valor;
			historico.push_back("Saque: R$ " + to_string(valor));
			cout << "Saque realizado!\n";
			return true;
		}
		cout << "Saldo e limite insuficientes!\n";
		return false;
	}

	void exibirDados() {
		cout << "\n--- CONTA CORRENTE ---\n";
		cout << "Numero: " << numero << endl;
		cout << "Titular: " << titular << endl;
		cout << "Saldo: R$ " << saldo << endl;
		cout << "Limite: R$ " << limiteChequeEspecial << endl;
	}
};

// ===== Conta Poupanca =====
class ContaPoupanca : public Conta {
private:
	double taxaJuros;

public:
	ContaPoupanca(string num, string nome, double valor, double taxa)
		: Conta(num, nome, valor) {
		taxaJuros = taxa;
	}

	void aplicarJuros() {
		double rendimento = saldo * taxaJuros / 100;
		saldo = saldo + rendimento;
		historico.push_back("Juros: R$ " + to_string(rendimento));
		cout << "Juros aplicados!\n";
	}

	bool sacar(double valor) {
		if (valor > 0 && valor <= saldo) {
			saldo = saldo - valor;
			historico.push_back("Saque: R$ " + to_string(valor));
			cout << "Saque realizado!\n";
			return true;
		}
		cout << "Saldo insuficiente!\n";
		return false;
	}

	void exibirDados() {
		cout << "\n--- CONTA POUPANCA ---\n";
		cout << "Numero: " << numero << endl;
		cout << "Titular: " << titular << endl;
		cout << "Saldo: R$ " << saldo << endl;
		cout << "Taxa de juros: " << taxaJuros << "%" << endl;
	}
};

// Procura a conta pelo numero (retorna nullptr se nao achar)
Conta* buscarConta(vector<Conta*> contas, string numero) {
	for (int i = 0; i < contas.size(); i++) {
		if (contas[i]->getNumero() == numero) {
			return contas[i];
		}
	}
	return nullptr;
}

int main() {
	vector<Conta*> contas;
	int opcao;
	string numero, titular;
	double saldo, valor, limite, taxa;
	Conta* conta;

	do {
		cout << "\n===== CAIXA ELETRONICO =====\n";
		cout << "1 - Cadastrar Conta Corrente\n";
		cout << "2 - Cadastrar Conta Poupanca\n";
		cout << "3 - Depositar\n";
		cout << "4 - Sacar\n";
		cout << "5 - Consultar Saldo\n";
		cout << "6 - Aplicar Juros\n";
		cout << "7 - Exibir Dados\n";
		cout << "8 - Historico\n";
		cout << "0 - Sair\n";
		cout << "Opcao: ";
		cin >> opcao;

		switch (opcao) {

		case 1:
			cout << "Numero da conta: ";
			cin >> numero;
			cout << "Titular: ";
			cin >> titular;
			cout << "Saldo inicial: ";
			cin >> saldo;
			cout << "Limite do cheque especial: ";
			cin >> limite;
			contas.push_back(new ContaCorrente(numero, titular, saldo, limite));
			cout << "Conta corrente cadastrada!\n";
			break;

		case 2:
			cout << "Numero da conta: ";
			cin >> numero;
			cout << "Titular: ";
			cin >> titular;
			cout << "Saldo inicial: ";
			cin >> saldo;
			cout << "Taxa de juros (%): ";
			cin >> taxa;
			contas.push_back(new ContaPoupanca(numero, titular, saldo, taxa));
			cout << "Conta poupanca cadastrada!\n";
			break;

		case 3:
			cout << "Numero da conta: ";
			cin >> numero;
			conta = buscarConta(contas, numero);
			if (conta != nullptr) {
				cout << "Valor do deposito: ";
				cin >> valor;
				conta->depositar(valor);
			} else {
				cout << "Conta nao encontrada!\n";
			}
			break;

		case 4:
			cout << "Numero da conta: ";
			cin >> numero;
			conta = buscarConta(contas, numero);
			if (conta != nullptr) {
				cout << "Valor do saque: ";
				cin >> valor;
				conta->sacar(valor);
			} else {
				cout << "Conta nao encontrada!\n";
			}
			break;

		case 5:
			cout << "Numero da conta: ";
			cin >> numero;
			conta = buscarConta(contas, numero);
			if (conta != nullptr) {
				cout << "Saldo atual: R$ " << conta->consultarSaldo() << endl;
			} else {
				cout << "Conta nao encontrada!\n";
			}
			break;

		case 6:
			cout << "Numero da conta: ";
			cin >> numero;
			conta = buscarConta(contas, numero);
			if (conta != nullptr) {
				conta->aplicarJuros();
			} else {
				cout << "Conta nao encontrada!\n";
			}
			break;

		case 7:
			cout << "Numero da conta: ";
			cin >> numero;
			conta = buscarConta(contas, numero);
			if (conta != nullptr) {
				conta->exibirDados();
			} else {
				cout << "Conta nao encontrada!\n";
			}
			break;

		case 8:
			cout << "Numero da conta: ";
			cin >> numero;
			conta = buscarConta(contas, numero);
			if (conta != nullptr) {
				conta->exibirHistorico();
			} else {
				cout << "Conta nao encontrada!\n";
			}
			break;

		case 0:
			cout << "Encerrando...\n";
			break;

		default:
			cout << "Opcao invalida!\n";
		}

	} while (opcao != 0);

	for (int i = 0; i < contas.size(); i++) {
		delete contas[i];
	}

	return 0;
}