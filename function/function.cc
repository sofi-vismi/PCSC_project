template <std::size_t N, std::size_t M>
class Function {

    public:

        Function() {

        };
        
        double evaluate(double variables[N])[M] {
            return relationship(variables);
        };
        void parseFromString() {
            Parser parser;
            relationship = parser.parse(expression, parseType=="function")
        };
    
        private:
            std::function<double[N], double[M]> relationship;
            std::string expression;
            
}