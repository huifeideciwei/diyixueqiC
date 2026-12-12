//#include <ctype.h>
//#include <errno.h>
//#include <math.h>
//#include <stdio.h>
//#include <stdlib.h>
//#include <string.h>
//
//#define INPUT_SIZE 512
//#define MAX_DEGREE 20
//#define EPSILON 1e-10
//
//typedef enum {
//    NODE_NUMBER,
//    NODE_VARIABLE,
//    NODE_ADD,
//    NODE_SUB,
//    NODE_MUL,
//    NODE_DIV,
//    NODE_POW,
//    NODE_FUNCTION,
//    NODE_NEGATIVE
//} NodeType;
//
//typedef enum {
//    FUNC_SIN,
//    FUNC_COS,
//    FUNC_TAN,
//    FUNC_LOG,
//    FUNC_LN,
//    FUNC_EXP,
//    FUNC_SQRT,
//    FUNC_ABS
//} FunctionType;
//
//typedef struct Node {
//    NodeType type;
//    double value;
//    FunctionType function;
//    struct Node *left;
//    struct Node *right;
//} Node;
//
//typedef struct {
//    const char *text;
//    size_t position;
//    int error;
//} Parser;
//
//static Node *new_node(NodeType type, Node *left, Node *right, double value)
//{
//    Node *node = (Node *)malloc(sizeof(Node));
//    if (node == NULL)
//        return NULL;
//    node->type = type;
//    node->value = value;
//    node->function = FUNC_SIN;
//    node->left = left;
//    node->right = right;
//    return node;
//}
//
//static Node *number_node(double value)
//{
//    return new_node(NODE_NUMBER, NULL, NULL, value);
//}
//
//static Node *variable_node(void)
//{
//    return new_node(NODE_VARIABLE, NULL, NULL, 0.0);
//}
//
//static Node *unary_node(NodeType type, Node *child)
//{
//    return new_node(type, child, NULL, 0.0);
//}
//
//static Node *binary_node(NodeType type, Node *left, Node *right)
//{
//    return new_node(type, left, right, 0.0);
//}
//
//static Node *function_node(FunctionType function, Node *child)
//{
//    Node *node = unary_node(NODE_FUNCTION, child);
//    if (node != NULL)
//        node->function = function;
//    return node;
//}
//
//static void free_tree(Node *node)
//{
//    if (node == NULL)
//        return;
//    free_tree(node->left);
//    free_tree(node->right);
//    free(node);
//}
//
//static void skip_spaces(Parser *parser)
//{
//    while (isspace((unsigned char)parser->text[parser->position]))
//        parser->position++;
//}
//
//static int match(Parser *parser, char character)
//{
//    skip_spaces(parser);
//    if (parser->text[parser->position] == character) {
//        parser->position++;
//        return 1;
//    }
//    return 0;
//}
//
//static Node *parse_expression(Parser *parser);
//
//static Node *parse_primary(Parser *parser)
//{
//    char *end;
//    double value;
//    char name[16];
//    size_t start;
//    size_t length;
//    FunctionType function;
//    Node *child;
//
//    skip_spaces(parser);
//    if (match(parser, '(')) {
//        child = parse_expression(parser);
//        if (!match(parser, ')'))
//            parser->error = 1;
//        return child;
//    }
//
//    if (parser->text[parser->position] == 'x' || parser->text[parser->position] == 'X') {
//        parser->position++;
//        return variable_node();
//    }
//
//    if (isalpha((unsigned char)parser->text[parser->position])) {
//        start = parser->position;
//        while (isalpha((unsigned char)parser->text[parser->position]))
//            parser->position++;
//        length = parser->position - start;
//        if (length >= sizeof(name)) {
//            parser->error = 1;
//            return NULL;
//        }
//        memcpy(name, parser->text + start, length);
//        name[length] = '\0';
//
//        if (strcmp(name, "pi") == 0)
//            return number_node(acos(-1.0));
//        if (strcmp(name, "e") == 0)
//            return number_node(exp(1.0));
//        if (strcmp(name, "sin") == 0)
//            function = FUNC_SIN;
//        else if (strcmp(name, "cos") == 0)
//            function = FUNC_COS;
//        else if (strcmp(name, "tan") == 0)
//            function = FUNC_TAN;
//        else if (strcmp(name, "log") == 0 || strcmp(name, "ln") == 0)
//            function = strcmp(name, "log") == 0 ? FUNC_LOG : FUNC_LN;
//        else if (strcmp(name, "exp") == 0)
//            function = FUNC_EXP;
//        else if (strcmp(name, "sqrt") == 0)
//            function = FUNC_SQRT;
//        else if (strcmp(name, "abs") == 0)
//            function = FUNC_ABS;
//        else {
//            parser->error = 1;
//            return NULL;
//        }
//        if (!match(parser, '(')) {
//            parser->error = 1;
//            return NULL;
//        }
//        child = parse_expression(parser);
//        if (!match(parser, ')'))
//            parser->error = 1;
//        return function_node(function, child);
//    }
//
//    skip_spaces(parser);
//    value = strtod(parser->text + parser->position, &end);
//    if (end == parser->text + parser->position) {
//        parser->error = 1;
//        return NULL;
//    }
//    parser->position = (size_t)(end - parser->text);
//    return number_node(value);
//}
//
//static Node *parse_power(Parser *parser)
//{
//    Node *left = parse_primary(parser);
//    if (left == NULL)
//        return NULL;
//    if (match(parser, '^'))
//        return binary_node(NODE_POW, left, parse_power(parser));
//    return left;
//}
//
//static Node *parse_unary(Parser *parser)
//{
//    if (match(parser, '+'))
//        return parse_unary(parser);
//    if (match(parser, '-'))
//        return unary_node(NODE_NEGATIVE, parse_unary(parser));
//    return parse_power(parser);
//}
//
//static Node *parse_term(Parser *parser)
//{
//    Node *left = parse_unary(parser);
//    while (left != NULL) {
//        if (match(parser, '*'))
//            left = binary_node(NODE_MUL, left, parse_unary(parser));
//        else if (match(parser, '/'))
//            left = binary_node(NODE_DIV, left, parse_unary(parser));
//        else
//            break;
//    }
//    return left;
//}
//
//static Node *parse_expression(Parser *parser)
//{
//    Node *left = parse_term(parser);
//    while (left != NULL) {
//        if (match(parser, '+'))
//            left = binary_node(NODE_ADD, left, parse_term(parser));
//        else if (match(parser, '-'))
//            left = binary_node(NODE_SUB, left, parse_term(parser));
//        else
//            break;
//    }
//    return left;
//}
//
//static Node *parse(const char *text)
//{
//    Parser parser = { text, 0, 0 };
//    Node *root = parse_expression(&parser);
//    skip_spaces(&parser);
//    if (root == NULL || parser.error || text[parser.position] != '\0') {
//        free_tree(root);
//        return NULL;
//    }
//    return root;
//}
//
//static double evaluate(const Node *node, double x, int *valid)
//{
//    double left;
//    double right;
//    double argument;
//
//    if (node == NULL) {
//        *valid = 0;
//        return 0.0;
//    }
//    if (node->type == NODE_NUMBER)
//        return node->value;
//    if (node->type == NODE_VARIABLE)
//        return x;
//    if (node->type == NODE_NEGATIVE)
//        return -evaluate(node->left, x, valid);
//    if (node->type == NODE_FUNCTION) {
//        argument = evaluate(node->left, x, valid);
//        if (!*valid)
//            return 0.0;
//        switch (node->function) {
//        case FUNC_SIN: return sin(argument);
//        case FUNC_COS: return cos(argument);
//        case FUNC_TAN: return tan(argument);
//        case FUNC_LOG:
//            if (argument <= 0.0) *valid = 0;
//            return *valid ? log10(argument) : 0.0;
//        case FUNC_LN:
//            if (argument <= 0.0) *valid = 0;
//            return *valid ? log(argument) : 0.0;
//        case FUNC_EXP: return exp(argument);
//        case FUNC_SQRT:
//            if (argument < 0.0) *valid = 0;
//            return *valid ? sqrt(argument) : 0.0;
//        case FUNC_ABS: return fabs(argument);
//        }
//    }
//
//    left = evaluate(node->left, x, valid);
//    right = evaluate(node->right, x, valid);
//    if (!*valid)
//        return 0.0;
//    switch (node->type) {
//    case NODE_ADD: return left + right;
//    case NODE_SUB: return left - right;
//    case NODE_MUL: return left * right;
//    case NODE_DIV:
//        if (fabs(right) < EPSILON) *valid = 0;
//        return *valid ? left / right : 0.0;
//    case NODE_POW:
//        if (left == 0.0 && right < 0.0) *valid = 0;
//        return *valid ? pow(left, right) : 0.0;
//    default: *valid = 0; return 0.0;
//    }
//}
//
//static Node *copy_tree(const Node *node)
//{
//    Node *copy;
//    if (node == NULL)
//        return NULL;
//    copy = new_node(node->type, copy_tree(node->left), copy_tree(node->right), node->value);
//    if (copy != NULL)
//        copy->function = node->function;
//    return copy;
//}
//
//static Node *derivative(const Node *node)
//{
//    Node *left;
//    Node *right;
//    if (node == NULL) return NULL;
//    switch (node->type) {
//    case NODE_NUMBER: return number_node(0.0);
//    case NODE_VARIABLE: return number_node(1.0);
//    case NODE_NEGATIVE: return unary_node(NODE_NEGATIVE, derivative(node->left));
//    case NODE_ADD:
//    case NODE_SUB:
//        return binary_node(node->type, derivative(node->left), derivative(node->right));
//    case NODE_MUL:
//        left = binary_node(NODE_MUL, derivative(node->left), copy_tree(node->right));
//        right = binary_node(NODE_MUL, copy_tree(node->left), derivative(node->right));
//        return binary_node(NODE_ADD, left, right);
//    case NODE_DIV:
//        left = binary_node(NODE_MUL, derivative(node->left), copy_tree(node->right));
//        right = binary_node(NODE_MUL, copy_tree(node->left), derivative(node->right));
//        return binary_node(NODE_DIV, binary_node(NODE_SUB, left, right),
//                           binary_node(NODE_POW, copy_tree(node->right), number_node(2.0)));
//    case NODE_POW:
//        if (node->right != NULL && node->right->type == NODE_NUMBER) {
//            left = binary_node(NODE_MUL, number_node(node->right->value),
//                               binary_node(NODE_POW, copy_tree(node->left), number_node(node->right->value - 1.0)));
//            return binary_node(NODE_MUL, left, derivative(node->left));
//        }
//        return NULL;
//    case NODE_FUNCTION:
//        left = derivative(node->left);
//        switch (node->function) {
//        case FUNC_SIN: right = function_node(FUNC_COS, copy_tree(node->left)); break;
//        case FUNC_COS: right = unary_node(NODE_NEGATIVE, function_node(FUNC_SIN, copy_tree(node->left))); break;
//        case FUNC_TAN: right = binary_node(NODE_DIV, number_node(1.0), binary_node(NODE_POW, function_node(FUNC_COS, copy_tree(node->left)), number_node(2.0))); break;
//        case FUNC_LOG: right = binary_node(NODE_DIV, number_node(1.0), binary_node(NODE_MUL, number_node(log(10.0)), copy_tree(node->left))); break;
//        case FUNC_LN: right = binary_node(NODE_DIV, number_node(1.0), copy_tree(node->left)); break;
//        case FUNC_EXP: right = function_node(FUNC_EXP, copy_tree(node->left)); break;
//        case FUNC_SQRT: right = binary_node(NODE_DIV, number_node(1.0), binary_node(NODE_MUL, number_node(2.0), function_node(FUNC_SQRT, copy_tree(node->left)))); break;
//        case FUNC_ABS: return NULL;
//        default: return NULL;
//        }
//        return binary_node(NODE_MUL, right, left);
//    default: return NULL;
//    }
//}
//
//static void print_number(double value)
//{
//    if (fabs(value - round(value)) < EPSILON)
//        printf("%.0f", value);
//    else
//        printf("%.6g", value);
//}
//
//static void print_tree(const Node *node)
//{
//    if (node == NULL) { printf("[unsupported]"); return; }
//    switch (node->type) {
//    case NODE_NUMBER: print_number(node->value); break;
//    case NODE_VARIABLE: printf("x"); break;
//    case NODE_NEGATIVE: printf("(-"); print_tree(node->left); printf(")"); break;
//    case NODE_ADD: case NODE_SUB: case NODE_MUL: case NODE_DIV: case NODE_POW:
//        printf("("); print_tree(node->left);
//        printf("%c", node->type == NODE_ADD ? '+' : node->type == NODE_SUB ? '-' : node->type == NODE_MUL ? '*' : node->type == NODE_DIV ? '/' : '^');
//        print_tree(node->right); printf(")"); break;
//    case NODE_FUNCTION:
//        printf("%s(", node->function == FUNC_SIN ? "sin" : node->function == FUNC_COS ? "cos" : node->function == FUNC_TAN ? "tan" : node->function == FUNC_LOG ? "log" : node->function == FUNC_EXP ? "exp" : node->function == FUNC_SQRT ? "sqrt" : node->function == FUNC_ABS ? "abs" : "ln");
//        print_tree(node->left); printf(")"); break;
//    }
//}
//
//static int polynomial(const Node *node, double coefficients[], int *degree)
//{
//    double left[MAX_DEGREE + 1] = { 0 };
//    double right[MAX_DEGREE + 1] = { 0 };
//    int i, j, power, base_degree, result_degree;
//    memset(coefficients, 0, sizeof(double) * (MAX_DEGREE + 1));
//    if (node->type == NODE_NUMBER) { coefficients[0] = node->value; *degree = 0; return 1; }
//    if (node->type == NODE_VARIABLE) { coefficients[1] = 1.0; *degree = 1; return 1; }
//    if (node->type == NODE_NEGATIVE) { if (!polynomial(node->left, coefficients, degree)) return 0; for (i = 0; i <= *degree; i++) coefficients[i] = -coefficients[i]; return 1; }
//    if (node->type == NODE_ADD || node->type == NODE_SUB) {
//        if (!polynomial(node->left, left, degree) || !polynomial(node->right, right, &power)) return 0;
//        *degree = *degree > power ? *degree : power;
//        for (i = 0; i <= *degree; i++) coefficients[i] = left[i] + (node->type == NODE_ADD ? right[i] : -right[i]);
//        return 1;
//    }
//    if (node->type == NODE_MUL) {
//        if (!polynomial(node->left, left, &i) || !polynomial(node->right, right, &j) || i + j > MAX_DEGREE) return 0;
//        *degree = i + j;
//        for (i = 0; i <= *degree; i++) for (j = 0; j <= *degree - i; j++) coefficients[i + j] += left[i] * right[j];
//        return 1;
//    }
//    if (node->type == NODE_POW && node->right != NULL && node->right->type == NODE_NUMBER && node->right->value >= 0 && node->right->value <= MAX_DEGREE && floor(node->right->value) == node->right->value) {
//        if (!polynomial(node->left, left, &base_degree)) return 0;
//        *degree = 0; coefficients[0] = 1.0;
//        for (i = 0; i < (int)node->right->value; i++) {
//            memset(right, 0, sizeof(right));
//            result_degree = *degree + base_degree;
//            for (j = 0; j <= *degree; j++)
//                for (power = 0; power <= base_degree; power++)
//                    right[j + power] += coefficients[j] * left[power];
//            memcpy(coefficients, right, sizeof(right));
//            *degree = result_degree;
//        }
//        return 1;
//    }
//    return 0;
//}
//
//static double integrate(const Node *node, double a, double b, int *valid)
//{
//    int steps = 10000, i;
//    double h = (b - a) / steps, sum = 0.0, x, value;
//    for (i = 0; i <= steps; i++) {
//        x = a + i * h; value = evaluate(node, x, valid);
//        if (!*valid) return 0.0;
//        sum += (i == 0 || i == steps ? 1.0 : (i % 2 ? 4.0 : 2.0)) * value;
//    }
//    return sum * h / 3.0;
//}
//
//static void process_expression(Node *root)
//{
//    int valid, choice, count, i;
//    double x, a, b, h, left, right, coefficients[MAX_DEGREE + 1];
//    Node *current;
//    printf("\n功能示例：\n");
//    printf("1 求值：输入表达式 sin(x)^2+cos(x)^2，再输入 x=1\n");
//    printf("2 求导：输入表达式 x^3+2*x^2-5*x+1\n");
//    printf("3 积分：输入表达式 sin(x)，再输入下限 0 和上限 3.1415926\n");
//    printf("4 极限：输入表达式 sin(x)/x，再输入趋近点 0 和步长 1e-5\n");
//    printf("5 泰勒展开：输入表达式 exp(x)，再输入展开点 0 和项数 6\n");
//    printf("6 符号积分：输入多项式 x^3+2*x，结果为 0.25*x^4+x^2+C\n");
//    printf("1 求值  2 求导  3 积分  4 极限  5 泰勒展开  6 多项式符号积分\n选择: ");
//    if (scanf("%d", &choice) != 1) return;
//    if (choice == 1) { printf("x = "); scanf("%lf", &x); valid = 1; printf("结果: %.10g\n", evaluate(root, x, &valid)); if (!valid) printf("定义域错误\n"); }
//    else if (choice == 2) { current = derivative(root); printf("导数: "); print_tree(current); printf("\n"); free_tree(current); }
//    else if (choice == 3) { printf("下限 上限: "); scanf("%lf%lf", &a, &b); valid = 1; printf("数值积分: %.10g\n", integrate(root, a, b, &valid)); if (!valid) printf("积分区间存在定义域错误\n"); }
//    else if (choice == 4) { printf("趋近点和步长(例如 0 1e-5): "); scanf("%lf%lf", &x, &h); valid = 1; left = evaluate(root, x - h, &valid); right = evaluate(root, x + h, &valid); if (valid) printf("极限近似: %.10g\n", (left + right) / 2.0); else printf("极限点附近无定义\n"); }
//    else if (choice == 5) { printf("展开点和项数: "); scanf("%lf%d", &x, &count); current = root; printf("Taylor: "); for (i = 0; i < count && current != NULL; i++) { valid = 1; printf("%s%.10g*(x-%.10g)^%d", i ? "+" : "", evaluate(current, x, &valid) / tgamma(i + 1.0), x, i); if (i + 1 < count) printf(" "); if (i + 1 < count) { Node *next = derivative(current); if (current != root) free_tree(current); current = next; } } printf("\n"); if (current != root) free_tree(current); }
//    else if (choice == 6) { int degree; if (!polynomial(root, coefficients, &degree)) printf("只支持多项式的符号积分\n"); else { printf("符号积分: "); for (i = degree + 1; i >= 1; i--) { if (fabs(coefficients[i - 1]) > EPSILON) { if (i != degree + 1 && coefficients[i - 1] >= 0) printf("+"); print_number(coefficients[i - 1] / i); if (i > 1) printf("*x^%d", i); } } printf("+C\n"); } }
//}
//
//int main(void)
//{
//    char input[INPUT_SIZE];
//    Node *root;
//    printf("科学计算器：支持 + - * / ^、sin cos tan ln log exp sqrt abs、变量 x\n");
//    printf("输入规则：乘法必须写 *，幂必须写 ^，函数必须使用括号，例如 2*x、x^2、sin(x)。\n");
//    printf("常量：pi、e；函数示例：sin(x)、cos(x)、tan(x)、ln(x)、log(x)、exp(x)、sqrt(x)、abs(x)\n");
//    printf("综合示例：sqrt(x^2+1)+log(10)+sin(pi/2)\n");
//    printf("输入 quit 退出。\n");
//    for (;;) {
//        printf("\n表达式: ");
//        if (fgets(input, sizeof(input), stdin) == NULL || strncmp(input, "quit", 4) == 0) break;
//        root = parse(input);
//        if (root == NULL) { printf("表达式错误，请检查括号、函数名和运算符。\n"); continue; }
//        process_expression(root);
//        free_tree(root);
//        while (getchar() != '\n' && !feof(stdin)) { }
//    }
//    return 0;
//}