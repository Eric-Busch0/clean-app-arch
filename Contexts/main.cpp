
// Option 1
#include <box_1.h>

// Option 2

#include <box.h>

class App
{
    public:
        App(SystemAssembly& ctx)
            : context{ctx}
        {

        }

        void run()
        {
            context.init();
            while(1)
            {
                // Do stuff
            }
        }

    private:
        SystemAssembly& context;
};


int main() {

    SystemAssembly& ctx = SystemAssembly::instance();
    App app(ctx);
    app.run();

    return 0;
}   