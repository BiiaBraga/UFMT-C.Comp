package Ex3_15;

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

    public static void displayAccount(Account accountToDisplay) { 
        System.out.printf("conta do(a) %s: $%.2f %n",accountToDisplay.getName(),accountToDisplay.getBalance());
}


    
}