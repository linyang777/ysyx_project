
//////////////////////////////////////////
function reg reg_input(input reg[7:0]x);
	reg_input = x[4]^x[3]^x[2]^x[0];
endfunction
//////////////////////////////////////
module register_rand8(
		input clk,
		input rst,
		output reg[7:0]x,
		output [6:0]seg0,seg1,
		output [7:0]seg2,seg3,seg4,seg5,seg6,seg7
		);
assign seg2= 8'b11111111;
assign seg3= 8'b11111111;
assign seg4= 8'b11111111;
assign seg5= 8'b11111111;
assign seg6= 8'b11111111;
assign seg7= 8'b11111111;

always@(posedge clk)begin
	if(rst)begin
		x<=8'd0;
	end else if(x==8'b0)begin
		x<=8'b00000001;
	end else begin
		x<={reg_input(x),x[7:1]};
		end
end

assign seg0 = seg_hex(x[3:0]);
assign seg1 = seg_hex(x[7:4]);

endmodule


		
