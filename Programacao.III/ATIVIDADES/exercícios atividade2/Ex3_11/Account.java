package Ex3_11;

//classe Account
public class Account {

    //declaração de instancia
    private String name;
    private double balance;

    // o construtor inicializa name com nome do parâmetro-------------------------------
    public Account(String name, Double balance){ // o nome do construtor é nome da classe 
        this.name = name;
        if(balance > 0.0){
            this.balance = balance;
        }
    }

    // método que deposita (adiciona) apenas uma quantia válida no saldo ----------------
    public void deposit(double depositAmount) { 
        if (depositAmount > 0.0){ // se depositAmount for válido 
        balance = balance + depositAmount; // o adiciona ao saldo 
        }
    }

    //método que saca (retira) apenas uma quantia válida no saldo -----------------------
    public void withdraw(double withdrawAmount) {
        if (balance - withdrawAmount >= 0.0) {
            balance = balance - withdrawAmount;
        } else {
            balance = balance - 0;
            System.out.printf("Withdrawal amount exceeded account balance!%n%n");
        }
    }

    //metodo setName --------------------------------------------------------------------
    public void setName(String name){
        this.name = name;
    }

    //metodo getName e getbalance -------------------------------------------------------
    public String getName(){
        return name;
    }
    public Double getBalance(){
        return balance;
    }


    
}