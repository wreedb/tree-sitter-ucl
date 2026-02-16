import io.github.treesitter.jtreesitter.Language;
import io.github.treesitter.jtreesitter.ucl.TreeSitterUcl;
import org.junit.jupiter.api.Test;

import static org.junit.jupiter.api.Assertions.assertDoesNotThrow;

public class TreeSitterUclTest {
    @Test
    public void testCanLoadLanguage() {
        assertDoesNotThrow(() -> new Language(TreeSitterUcl.language()));
    }
}
