Module.onRuntimeInitialized = () => { start(); }
var canvas = document.getElementById("grille");
var g = null
var size = 83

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
    if (Module._is_empty(g, i, j)) {
        Module._play_move(g, i, j, 2);
        console.log(Module._get_number(g, i, j));
    } else {
        Module._play_move(g, i, j, 0);
    }

    printGame(g);

    if (Module._is_over(g))
        setTimeout(function () { alert("You win! Wanna play again?"); }, 0);
}

function canvasRightClick(event) {
    var mouse_x = event.offsetX, mouse_y = event.offsetY;
    event.preventDefault(); 
    var i = Math.floor(mouse_y / size);
    var j = Math.floor(mouse_x / size);
    if (Module._is_empty(g, i, j)) {
        Module._play_move(g, i, j, 1);
    } else {
        Module._play_move(g, i, j, 0);
    }

    printGame(g);

    if (Module._is_over(g))
        setTimeout(function () { alert("You win! Wanna play again?"); }, 0);
}


function printGame(g) {
    console.log("RENDER");
    var ctx = canvas.getContext("2d");
    ctx.clearRect(0, 0, canvas.width, canvas.height);

    var nb_rows = Module._get_nb_rows(g);
    var nb_cols = Module._get_nb_cols(g);
    var cellSize = Math.min(canvas.width / nb_cols, canvas.height / nb_rows);

    // Vẽ lưới
    ctx.strokeStyle = "#F98270";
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
