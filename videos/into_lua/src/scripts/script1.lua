-- variables globales

var_nombre = "Moises Arias"
var_edad = 22

config = {
    title = "Tabla con LUA",
    fullscreen = true,
    resolution = {
        width = 800,
        heigth = 600,
    },
}

function factorial(n)
    if n == 1 then 
        return 1
    end
    return n* factorial(n-1)
end

print("[LUA] Nombre: "..var_nombre)
print("[LUA] Edad: "..var_edad)

var_pow = pow(2, 4)
print("[LUA] 2^4 = "..var_pow)
