const monitor = require('./build/Release/monitor.node');

function displayInfo() {
    const cpu = monitor.getCPU();
    const ram = monitor.getRam();

    console.log(`Name: ${cpu.name} | Total RAM: ${ram.total} GB`);

    console.log(`Number of processors: ${cpu.numberOfProcessors}                   | Available: ${ram.available} GB`);

    console.log(`Architecture: ${cpu.architecture}                          | Used: ${ram.used} GB`);

    console.log(`Page Size: ${cpu.pageSize}                            | Load: ${ram.load}%`);

    console.log(`Revision: ${cpu.revision}`);

    console.log(`Level: ${cpu.level}`);

}

console.log("");
console.log("----------------");
console.log("");
displayInfo();
setInterval(() => {
    const cpu = monitor.getCPU();
    if (cpu.usage >= 0) {
        console.log(`Usage: ${cpu.usage}`)
    }
}, 1000);
console.log("");
console.log("----------------");
console.log("");



