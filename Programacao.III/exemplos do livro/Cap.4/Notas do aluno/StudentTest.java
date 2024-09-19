public class StudentTest {

    public static void main (String[] args) {

        Student Student1 = new Student("Lucas Silva", 100.0);
        Student Student2 = new Student("Bianca Alves", 30.0);

        System.out.printf("%s's letter grade is: %s%n", Student1.getName(),Student1.getLetterGrade()); 
        System.out.printf("%s's letter grade is: %s%n", Student2.getName(),Student2.getLetterGrade());
        
    }
}
