////////////////////////////////
function reg[2:0] encoder83(input [7:0]a);
	integer i;
	if(a==8'b00000000) encoder83=3'bxxx;
	for(i=0;i<=7;i++)
		if(a[i]) encoder83 = i[2:0];//直接转换为相应三位二进制
endfunction
///////////////////////////////////
function reg[6:0] decoder37(input reg[2:0]b);
	case(b)
		3'd0:decoder37 = ~(7'b1111110);
		3'd1:decoder37 = ~(7'b0110000);
		3'd2:decoder37 = ~(7'b1101101);
		3'd3:decoder37 = ~(7'b1111001);
		3'd4:decoder37 = ~(7'b0110011);
		3'd5:decoder37 = ~(7'b1011011);
		3'd6:decoder37 = ~(7'b1011111);
		3'd7:decoder37 = ~(7'b1110000);
		
		default: decoder37 = 7'b1111111;
	endcase
endfunction
//////////////////////////////////////////////

module encoder_83(
		input [7:0]x,
		input en,
		output reg [2:0]y,
		output reg [6:0]seg
		);

always@(*)
	if(en && x!=8'd0)begin
		y=encoder83(x);
		seg=decoder37(y);
	end else begin
		y=3'd0;
		seg=7'b1111111;
	end
endmodule

