Module.onRuntimeInitialized = () => { start(); }
var canvas = document.getElementById("grille");
var g = null;
var nb_rows = null;
var nb_cols = null;
var size = null;

function loadImage(path){
    var img = new Image();
    img.src = path;
    return img;
}
const textures = {
    EMPTY: { _: loadImage("misc/EMP.png") },
    ENDPOINT: {
        0: loadImage("misc/EN.png"), // NORTH
        1: loadImage("misc/EE.png"), // EAST
        2: loadImage("misc/ES.png"), // SOUTH
        3: loadImage("misc/EW.png"), // WEST
    },
    SEGMENT: {
        0: loadImage("misc/SN.png"),
        1: loadImage("misc/SE.png"),
        2: loadImage("misc/SS.png"),
        3: loadImage("misc/SW.png"),
    },
    CORNER: {
        0: loadImage("misc/CN.png"),
        1: loadImage("misc/CE.png"),
        2: loadImage("misc/CS.png"),
        3: loadImage("misc/CW.png"),
    },
    TEE: {
        0: loadImage("misc/TN.png"),
        1: loadImage("misc/TE.png"),
        2: loadImage("misc/TS.png"),
        3: loadImage("misc/TW.png"),
    },
    CROSS: { _: loadImage("misc/CR.png") },
};


canvas.addEventListener('click', canvasLeftClick);       
canvas.addEventListener('contextmenu', canvasRightClick);

function canvasLeftClick(event) {
    var mouse_x = event.offsetX, mouse_y = event.offsetY;
    event.preventDefault(); 
    var i = Math.floor(mouse_y / size);
    var j = Math.floor(mouse_x / size);
    console.log("Clicked " , i, j);

    Module._play_move(g, i, j, 1);

    printGame(g);

    if (Module._won(g))
        setTimeout(function () { alert("You win! Wanna play again?"); }, 0);

}

function canvasRightClick(event) {
    var mouse_x = event.offsetX, mouse_y = event.offsetY;
    event.preventDefault(); 
    var i = Math.floor(mouse_y / size);
    var j = Math.floor(mouse_x / size);
    Module._play_move(g, i, j, -1);

    printGame(g);

    if (Module._is_over(g))
        setTimeout(function () { alert("You win! Wanna play again?"); }, 0);
}


function printGame(g) {
    console.log("RENDER");
    var ctx = canvas.getContext("2d");
    ctx.clearRect(0, 0, canvas.width, canvas.height);

    var nb_rows = Module._nb_rows(g);
    var nb_cols = Module._nb_cols(g);
    var cellSize = Math.min(canvas.width / nb_cols, canvas.height / nb_rows);

    // Vẽ lưới
    ctx.strokeStyle = "#000000";
    for (var row = 0; row <= nb_rows; row++) {
        var y = row * cellSize;
        ctx.beginPath();
        ctx.moveTo(0, y);
        ctx.lineTo(cellSize * nb_cols, y);
        ctx.stroke();
    }
    for (var col = 0; col <= nb_cols; col++) {
        var x = col * cellSize;
        ctx.beginPath();
        ctx.moveTo(x, 0);
        ctx.lineTo(x, cellSize * nb_rows);
        ctx.stroke();
    }

    // Vẽ từng mảnh (shape + orientation)
    for (var row = 0; row < nb_rows; row++) {
        for (var col = 0; col < nb_cols; col++) {
            var shape = Module._get_piece_shape(g, row, col);
            var dir = Module._get_piece_orientation(g, row, col);

            var img = null;
            switch (shape) {
                case 0: // EMPTY
                    img = textures.EMPTY._;
                    break;
                case 1: // ENDPOINT
                    img = textures.ENDPOINT[dir];
                    break;
                case 2: // SEGMENT
                    img = textures.SEGMENT[dir];
                    break;
                case 3: // CORNER
                    img = textures.CORNER[dir];
                    break;
                case 4: // TEE
                    img = textures.TEE[dir];
                    break;
                case 5: // CROSS
                    img = textures.CROSS._;
                    break;
            }
            if (img) {
                ctx.drawImage(img, col * cellSize, row * cellSize, cellSize, cellSize);
            }
        }
    }
}

const size_select=document.getElementById("size_selector"); //Size selector, gen new game when a new size is chose 
size_select.addEventListener("change", function () {
    var value=size_select.value;
    var [i, j] = value.split("x").map(Number); //Split the string into 2 ints i j
    console.log("Grid size:", i, j);
    nb_rows = i;
    nb_cols = j;
    g = Module._new_random(nb_rows,nb_cols, 0,0,0);
    printGame(g);
});

const undo = document.getElementById("undo"); //Button ddeer undo
undo.addEventListener("click", function () {
    Module._undo(g);
    printGame(g);
});
const redo = document.getElementById("redo");   //Redo
redo.addEventListener("click", function () {
    Module._redo(g);
    printGame(g);
    if (Module._won(g))
        setTimeout(function () { alert("You win! Wanna play again?"); }, 0);
});

const random = document.getElementById("random");//Random game
random.addEventListener("click", function () {
    let wrapping = Math.floor(Math.random() * 2) ; //Random boolean
    let nb_emp = Math.floor(Math.random() * 3) ;
    let nb_extr = Math.floor(Math.random() * 3);
    let rows = Math.floor(Math.random() * 10)+1 ;
    let cols = Math.floor(Math.random() * 10)+1 ;
    g=Module._new_random(rows,cols,wrapping,nb_emp,nb_extr); //Idk should i just random on nb_rows and cols but
                                                             //           too afraid to try
    nb_rows = Module._nb_rows(g);
    nb_cols = Module._nb_cols(g);
    printGame(g);
});

const shuffle = document.getElementById("shuffle"); //Rhuffle button
shuffle.addEventListener("click", function () {
    Module._shuffle(g);
    printGame(g);
});

const restart = document.getElementById("restart"); //Restart button
restart.addEventListener("click", function () {
    Module._reset(g);
    printGame(g);
});

const solve = document.getElementById("solve"); //Solve button
solve.addEventListener("click", function () {
    let solvable=Module._solve(g);
    if(solvable)
        printGame(g);
    
});


function start() {
    console.log("call start routine");
    g = Module._new_default();
    nb_rows = Module._nb_rows(g);
    nb_cols = Module._nb_cols(g);
    size = Math.min(canvas.width / nb_cols, canvas.height / nb_rows);
    Module._play_move(g, 0, 0, 1);
    printGame(g);
}

rules.addEventListener("click", function () {
    Popup.classList.add("show");
});
closePopup.addEventListener("click", function () {
    Popup.classList.remove("show");
});
window.addEventListener("click", function (event) {
    if (event.target == Popup) {
        Popup.classList.remove("show");
    }
});

controls.addEventListener("click", function () {
    Popup1.classList.add("show");
});
closePopup1.addEventListener("click", function () {
    Popup1.classList.remove("show");
});
window.addEventListener("click", function (event) {
    if (event.target == Popup1) {
        Popup1.classList.remove("show");
    }
});