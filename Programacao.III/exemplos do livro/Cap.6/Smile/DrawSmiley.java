package Smile;

// Desenhando um rosto sorridente com cores e formas preenchidas.
import java.awt.Color;
import java.awt.Graphics;
import javax.swing.JPanel;

public class DrawSmiley extends JPanel {
 
    public void paintComponent(Graphics g){
        super.paintComponent(g);

        // desenha o rosto
        g.setColor(Color.PINK); 
        g.fillOval(10, 10, 200, 200);
 
        // desenha os olhos com detalhes
        g.setColor(Color.BLACK); 
        g.fillOval(55, 65, 30, 30); 
        g.fillOval(135, 65, 30, 30);
        g.setColor(Color.WHITE); 
        g.fillOval(56, 66, 27, 27); 
        g.fillOval(136, 66, 27, 27);
        g.setColor(Color.BLUE); 
        g.fillOval(59, 69, 25, 25); 
        g.fillOval(139, 69, 25, 25);
        g.setColor(Color.BLACK); 
        g.fillOval(67, 76, 17, 17); 
        g.fillOval(147, 76, 17, 17);

        //desenha o nariz
        g.setColor(Color.BLACK); 
        g.fillOval(102, 106, 7, 7); 
        g.fillOval(112, 106, 7, 7);

        // desenha a boca
        g.setColor(Color.WHITE);
        g.fillOval(50, 110, 120, 60);
 
        // "retoca" a boca para criar um sorriso
        g.setColor(Color.PINK); 
        g.fillRect(50, 110, 120, 30);
        g.fillOval(50, 120, 120, 40);
    }
} // fim da classe DrawSmiley
